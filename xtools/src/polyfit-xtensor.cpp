#include<cstdio>
#include<cstdlib>
#include <xstdlib.h>
#include <xio.h>
#include <vector>
#include <limits>
#include <stdexcept>

#include <xtensor.hpp>
//#include <xtensor/xarray.hpp>
//#include <xtensor/xtensor.hpp>
//#include <xtensor/xbuilder.hpp>     // xt::zeros
//#include <xtensor/xview.hpp>
//#include <xtensor/xadapt.hpp>
//#include <xtensor-blas/xblas.hpp> // xt::linalg::solve, xt::linalg::dot, xt::linalg::transpose
//#include "xtensor-blas/xlinalg.hpp"

// Solves the symmetric positive-definite system A x = b for x, using
// Cholesky decomposition (A = L L^T), entirely in long double precision.
// A must be symmetric positive-definite (true for X^T X in a well-posed
// least-squares fit). Throws std::runtime_error if A is not SPD.
xt::xtensor<long double, 1> CholeskySolve(
    const xt::xtensor<long double, 2>& mA,
    const xt::xtensor<long double, 1>& vB)
{
    const std::size_t n = mA.shape()[0];

    if (mA.shape()[1] != n || vB.shape()[0] != n)
    {
        throw std::invalid_argument("CholeskySolve: mismatched dimensions.");
    }

    // --- Cholesky decomposition: A = L * L^T ---
    xt::xtensor<long double, 2> mL = xt::zeros<long double>({n, n});

    for (std::size_t i = 0; i < n; ++i)
    {
        for (std::size_t j = 0; j <= i; ++j)
        {
            long double sum = mA(i, j);

            for (std::size_t k = 0; k < j; ++k)
            {
                sum -= mL(i, k) * mL(j, k);
            }

            if (i == j)
            {
                if (sum <= 0.0L)
                {
                    throw std::runtime_error(
                        "CholeskySolve: matrix is not positive-definite "
                        "(fit may be ill-conditioned or under-determined)."
                    );
                }
                mL(i, j) = std::sqrt(sum);
            }
            else
            {
                mL(i, j) = sum / mL(j, j);
            }
        }
    }

    // --- Forward substitution: solve L y = b ---
    xt::xtensor<long double, 1> vY = xt::zeros<long double>({n});

    for (std::size_t i = 0; i < n; ++i)
    {
        long double sum = vB(i);

        for (std::size_t k = 0; k < i; ++k)
        {
            sum -= mL(i, k) * vY(k);
        }

        vY(i) = sum / mL(i, i);
    }

    // --- Back substitution: solve L^T x = y ---
    xt::xtensor<long double, 1> vX = xt::zeros<long double>({n});

    for (std::size_t ii = 0; ii < n; ++ii)
    {
        const std::size_t i = n - 1 - ii;
        long double sum = vY(i);

        for (std::size_t k = i + 1; k < n; ++k)
        {
            sum -= mL(k, i) * vX(k);
        }

        vX(i) = sum / mL(i, i);
    }

    return vX;
}

xt::xtensor<long double, 1> PolyFitLeastSquares(
    const std::vector<long double>& vX,
    const std::vector<long double>& vY,
    unsigned int uiDegree)
{
    if (vX.size() != vY.size())
    {
        throw std::invalid_argument("vX and vY must be the same size.");
    }

    const std::size_t nPoints = vX.size();
    const std::size_t nCoeffs = static_cast<std::size_t>(uiDegree) + 1;

    if (nPoints < nCoeffs)
    {
        throw std::invalid_argument("Not enough data points for the requested polynomial degree.");
    }

    // Build the design (Vandermonde) matrix mX: columns are {1, x, x^2, ..., x^uiDegree}
    xt::xtensor<long double, 2> mX = xt::zeros<long double>({nPoints, nCoeffs});

    for (std::size_t i = 0; i < nPoints; ++i)
    {
        long double xPow = 1.0L;
        const long double xVal = vX[i];

        for (std::size_t j = 0; j < nCoeffs; ++j)
        {
            mX(i, j) = xPow;
            xPow *= xVal;
        }
    }

    // Adapt vY into an xtensor without copying the underlying data
    auto vYVec = xt::adapt(vY, {nPoints});

    // Normal equations: (X^T X) b = X^T y
    xt::xtensor<long double, 2> mXtX = xt::zeros<long double>({nCoeffs, nCoeffs});
    xt::xtensor<long double, 1> vXty = xt::zeros<long double>({nCoeffs});

    for (std::size_t i = 0; i < nCoeffs; ++i)
    {
        for (std::size_t j = 0; j < nCoeffs; ++j)
        {
            long double sum = 0.0L;
            for (std::size_t k = 0; k < nPoints; ++k)
            {
                sum += mX(k, i) * mX(k, j);
            }
            mXtX(i, j) = sum;
        }

        long double sumY = 0.0L;
        for (std::size_t k = 0; k < nPoints; ++k)
        {
            sumY += mX(k, i) * vYVec(k);
        }
        vXty(i) = sumY;
    }

    // Solve for b using our long-double Cholesky solver
    xt::xtensor<long double, 1> vB = CholeskySolve(mXtX, vXty);

    return vB;
}

long double SumOfResiduals(
    const std::vector<long double>& vX,
    const std::vector<long double>& vY,
    const xt::xtensor<long double, 1>& vB)
{
    if (vX.size() != vY.size())
    {
        throw std::invalid_argument("vX and vY must be the same size.");
    }

    const std::size_t nPoints = vX.size();
    const std::size_t nCoeffs = vB.size();

    long double sumResiduals = 0.0L;

    for (std::size_t i = 0; i < nPoints; ++i)
    {
        // Evaluate the fitted polynomial at vX[i]
        long double yFit = 0.0L;
        long double xPow = 1.0L;
        const long double xVal = vX[i];

        for (std::size_t j = 0; j < nCoeffs; ++j)
        {
            yFit += vB(j) * xPow;
            xPow *= xVal;
        }

        const long double residual = vY[i] - yFit;
        sumResiduals += residual;
    }

    return sumResiduals;
}


bool PositivityTest(
    const std::vector<long double>& vX,
    const xt::xtensor<long double, 1>& vB)
{
    bool bIsPositive = true;
    const std::size_t nPoints = vX.size();
    const std::size_t nCoeffs = vB.size();

    long double sumResiduals = 0.0L;

    for (std::size_t i = 0; i < nPoints && bIsPositive; ++i)
    {
        // Evaluate the fitted polynomial at vX[i]
        long double yFit = 0.0L;
        long double xPow = 1.0L;
        const long double xVal = vX[i];
    
        for (std::size_t j = 0; j < nCoeffs; ++j)
        {
            yFit += vB(j) * xPow;
            xPow *= xVal;
        }
        bIsPositive = yFit >= 0.0;
        if (!bIsPositive)
        {
            fprintf(stderr," Positivity test failed at %.7Le (%.7Le).\n",xVal,yFit);
        }
    }

    return bIsPositive;
}

int main(int i_iArg_Count, const char * i_lpszArg_Values[])
{
    int iError_Code = 0;
	xdataset	cData;
	unsigned int uiFile_Idx = -1;
	unsigned int uiX_Col = xParse_Command_Line_Int(i_iArg_Count,i_lpszArg_Values,"--xcol", -1);
	unsigned int uiY_Col = xParse_Command_Line_Int(i_iArg_Count,i_lpszArg_Values,"--ycol", -1);
	unsigned int uiStartDegree = xParse_Command_Line_Int(i_iArg_Count,i_lpszArg_Values,"--degree", 2);
	unsigned int uiMaxDegree = xParse_Command_Line_Int(i_iArg_Count,i_lpszArg_Values,"--max-degree", 3);
	bool bFindDegree = xParse_Command_Line_Exists(i_iArg_Count,i_lpszArg_Values,"--find-degree");
	bool bRequirePositive = xParse_Command_Line_Exists(i_iArg_Count,i_lpszArg_Values,"--require-positive");
	unsigned int uiHeaderRows = xParse_Command_Line_Int(i_iArg_Count,i_lpszArg_Values,"--headers", 1);
	bool bHelp = xParse_Command_Line_Exists(i_iArg_Count,i_lpszArg_Values,"--help");
	bHelp |= xParse_Command_Line_Exists(i_iArg_Count,i_lpszArg_Values,"-help");
	bHelp |= xParse_Command_Line_Exists(i_iArg_Count,i_lpszArg_Values,"-?");
	bHelp |= xParse_Command_Line_Exists(i_iArg_Count,i_lpszArg_Values,"-h");
	
	bool bSuccess = false;


    if (!bHelp)
    {
	    if (uiX_Col == -1)
	    {
		    if (uiY_Col != 0)
			    uiX_Col = 0;
		    else
		    {
			    fprintf(stderr,"Error - X column not specified but Y column set to 0\n");
			    iError_Code = 1;
	        }
	    }
	    if (uiY_Col == -1)
	    {
		    if (uiX_Col != 1)
			    uiY_Col = 1;
		    else
		    {
			    fprintf(stderr,"Error - Y column not specified but X column set to 1\n");
			    iError_Code = 2;
	        }
	    }
	    if (uiStartDegree < 1)
	    {
	        fprintf(stderr, "Error - degree is 0 or 1. Use linfit for average.");
        	iError_Code = 3;
	    }
	    if (i_iArg_Count == 1)
	    {
	        fprintf(stderr, "Error - must specify a csv file to process.");
        	iError_Code = 4;
	    }
	    FILE * fileTest = fopen(i_lpszArg_Values[i_iArg_Count - 1],"rb");
	    if (fileTest == NULL)
	    {
	        fprintf(stderr, "Error - could not open %s.",i_lpszArg_Values[i_iArg_Count - 1]);
        	iError_Code = 5;
	    }
	    else
	        fclose(fileTest);
	        
	    if (bFindDegree && uiMaxDegree < uiStartDegree)
	    {
	        fprintf(stderr, "Error - max degree %i is less than starting degree %i.",uiMaxDegree,uiStartDegree);
        	iError_Code = 6;
	    }
    }
        
    if (iError_Code == 0 && !bHelp)
    {
        if (!bFindDegree)
            uiMaxDegree = uiStartDegree;
    	uiFile_Idx = i_iArg_Count - 1;
	    if (uiFile_Idx > 0)
	    {	
		    cData.ReadDataFile(i_lpszArg_Values[uiFile_Idx],false,false,',',1);
		    
		    std::vector<long double> vX;//(cData.GetNumRows(), cData.GetElementArray(uiX_Col));
		    std::vector<long double> vY;//(cData.GetNumRows(), cData.GetElementArray(uiY_Col));
		    bool bOneSuccessful = false;
		    unsigned int uiBestDegree;
		    
		    double * lpdX = cData.GetElementArray(uiX_Col);
		    double * lpdY = cData.GetElementArray(uiY_Col);
		    unsigned int uiDataSize = cData.GetNumRows();
		    
		    for (unsigned int uiI = 0; uiI < uiDataSize; uiI++)
		    {
		        vX.push_back(lpdX[uiI]);
		        vY.push_back(lpdY[uiI]);
		    }

//            vX = cData[uiX_Col]; // x values for each entry in the data table
//            vY = cData[uiY_Col]; // y values for each entry in the data table
            
            xt::xtensor<long double, 1> vBbest;
            
            long double dSmin = std::numeric_limits<long double>::max();

            printf("Starting fit for %s (Xcol = %i,Ycol = %i)\n",i_lpszArg_Values[uiFile_Idx],uiX_Col,uiY_Col);
            for (unsigned int uiDegree = uiMaxDegree; uiDegree >= uiStartDegree; uiDegree--)
            {
                bSuccess = true;
		        printf("Trying degree %i\n",uiDegree);
		        xt::xtensor<long double, 1> vB;
		        try {
		        vB = PolyFitLeastSquares(vX, vY, uiDegree);
		        } catch(const std::exception& e)
		        {
                    fprintf(stderr, "Failed due to no matrix solution.\n");
		            bSuccess = false;
		        }
		        long double dS = std::numeric_limits<long double>::max();
		        if (bSuccess)
		        {
		            dS = SumOfResiduals(vX, vY, vB);
	                if (bRequirePositive) // test to see if the polynomial results in only positive values through the range of x
	                {
	                    printf("testing positive\n");
	                    bSuccess = PositivityTest(vX,vB);
	                    if (!bSuccess)
	                    {
	                        fprintf(stderr, "Failed due to positivity requirement.\n");
	                    }
	                }
	            }
    	        if (bSuccess)
    	        {
	                printf("success %Le %i\n",dS,uiDegree);
	                if (!std::isnan(dS) && dS < dSmin)
	                {
	                    dSmin = dS;
	                    uiBestDegree = uiDegree;
	                    vBbest = vB;
                        bOneSuccessful = true;
                    }
                }
            }
	        if (bOneSuccessful)
	        {
	            for (unsigned int uiDegree = 0; uiDegree <= uiBestDegree; uiDegree++)
	            {
//	                long double dA = cPoly_Best.GetCoeff(uiDegree);
//    		        printf("A(%i) = %.17Le\n",uiDegree,vA[uiDegree]);
    		        printf("A(%i) = %.17Le\n",uiDegree,vBbest(uiDegree));
    		    }
    		    printf("S=%.3e\n",dSmin);
    		    
	        }
	        else
	        {
		        fprintf(stderr,"Convergence failed\n");
		        iError_Code = 7;
		    }
	    }
	    else
	    {
	        fprintf(stderr,"Invalid file index\n");
	        iError_Code = 8;
	    }
	}
	else
	{
	    fprintf(stderr,"Usage: %s <options> <filepath>\n",i_lpszArg_Values[0]);
	    fprintf(stderr,"Performs a polynomial fit on the data in column 0 (x) and 1 (y) of the specified file. Assumes 1 header line. Filepath and options may appear in any order\n");
	    fprintf(stderr,"Options:\n");
	    fprintf(stderr,"    --xcol=<col>        - specifies the column to use as the x data.\n");
	    fprintf(stderr,"    --ycol=<col>        - specifies the column to use as the y data.\n");
	    fprintf(stderr,"    --start-degree=<int>  - specifies the degree of the polynomial, or starting point if --find-degree specified.\n");
	    fprintf(stderr,"    --find-degree       - test polynomials between start-degree and max-degree, inclusive\n");
	    fprintf(stderr,"    --max-degree=<int>  - specifies the maximum degree of the polynomial when --find-degree specified.\n");
	    fprintf(stderr,"    --require-positive  - requires that the polynomial generates positive values at all x in the data file.\n");
	    fprintf(stderr,"    --headers=<int>     - specifies how many header lines are in the data set.\n");
	    fprintf(stderr,"    -?,-h,-help,--help  - Show this help.\n");

	    fprintf(stderr,"\n%s",i_lpszArg_Values[0]);
	    for (unsigned int uiI = 1; uiI < i_iArg_Count; uiI++)
	    {
		    fprintf(stderr," %s",i_lpszArg_Values[uiI]);
	    }
	    fprintf(stderr,"\n");
	}


	return iError_Code;
}
