#include<cstdio>
#include<cstdlib>
#include <xstdlib.h>
#include <xio.h>
#include <xlinalg.h>
#include <xfit.h>
#include <vector>
#include <limits>


xvector_long Poly_Function(const long double &i_dX, const xvector_long & i_vA, void * io_lpvData)
{
    unsigned int uiDegree = i_vA.Get_Size() - 1;
	xvector_long vRet(uiDegree + 2);
	xvector_long vXp(uiDegree + 1);
	vRet.Zero();
	long double dF;
	
	long double dXp = 1.0;
	for (unsigned int uiI = 0; uiI < uiDegree + 1; uiI++)
	{
	    vRet[0] += i_vA[uiI] * dXp;
	    vRet[uiI] = dXp;
	    dXp *= i_dX;
	}
	
//	printf("pf: %e %e\n",i_dX, vRet[0]);
	
	return vRet;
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
		    long double dX0 = cData.GetElement(uiX_Col,0);
		    long double dY0 = cData.GetElement(uiY_Col,0);
		    long double dXend = cData.GetElement(uiX_Col,cData.GetNumElements() - 1);
		    long double dYend = cData.GetElement(uiY_Col,cData.GetNumElements() - 1);
		    long double dSlope = (dYend - dY0) / (dXend - dX0);
		    long double dYint = dY0 - dSlope * dX0;
		    
		    

		    std::vector<long double> vX;
		    std::vector<long double> vY;
		    std::vector<long double> vW;
		    for (unsigned int uiI = 0; uiI < cData.GetNumElements(); uiI++)
		    {
			    vX.push_back(cData.GetElement(uiX_Col,uiI));
			    vY.push_back(cData.GetElement(uiY_Col,uiI));
			    vW.push_back(cData.GetElement(uiY_Col,uiI) * 0.00001);
		    }
		    xvector_long xvX(vX);
		    xvector_long xvY(vY);
		    xvector_long xvW(vW);
            printf("x has %i values and y has %i values\n",vX.size(), vY.size());
            printf("vx has %i values and vy has %i values\n",xvX.Get_Size(), xvY.Get_Size());
		    xsquare_matrix_long cCovariance_Matrix(2);
		    long double dSmin;
		    bool bSuccess = false;
		    bool bOneSuccessful = false;
		    unsigned int uiBestDegree = -1;
       		xpolynomial_long cPoly_Best;
//            xpolynomial cPoly;
// c          cPoly.Set_Allocated_Memory(uiMaxDegree);
            long double dSminMin = std::numeric_limits<long double>::max();
            printf("Starting fit for %s (Xcol = %i,Ycol = %i)\n",i_lpszArg_Values[uiFile_Idx],uiX_Col,uiY_Col);
            for (unsigned int uiDegree = uiMaxDegree; uiDegree >= uiStartDegree; uiDegree--)
            {
		        printf("Trying degree %i\n",uiDegree);
        		xvector_long vA(uiDegree + 1);
        		xpolynomial_long cPoly;
		        for (unsigned int uiI = 0; uiI <= uiDegree; uiI++)
        		    vA.Set(uiI,1.0);
//        		bSuccess = GeneralFit(xvX, xvY,xvW, Poly_Function, vA, cCovariance_Matrix, dSmin, NULL);
                bSuccess = PolynomialFit(xvX, xvY, xvW, uiDegree, cPoly, cCovariance_Matrix, dSmin);
		        if (bSuccess)
		        {
		            if (bRequirePositive) // test to see if the polynomial results in only positive values through the range of x
		            {
		                printf("testing positive\n");
		                for (unsigned int uiX = 0; uiX < xvX.Get_Size(); uiX++)
		                {
                            long double dXp = 1.0;
                            long double dY = 0.0;
                            for (unsigned int uiI = 0; uiI < uiDegree + 1; uiI++)
		                    {
		                        dY += vA[uiI] * dXp;
		                        dXp *= dXp;
		                    }
	                        if (dY < 0)
	                        {
	                            bSuccess = false;
	                            printf("failed due to negative values\n");
	                        }
		                }
		            }
	    	        if (bSuccess)
	    	        {
		                printf("success %f %i\n",dSmin,uiDegree);
		                if (std::isnan(dSminMin) || dSmin < dSminMin)
		                {
		                    dSminMin = dSmin;
		                    uiBestDegree = uiDegree;
		                    cPoly_Best = cPoly;
	                        bOneSuccessful = true;
	                    }
	                }
		        }
            }
	        if (bOneSuccessful)
	        {
        		xvector_long vA(uiBestDegree + 1);
//          		bSuccess = GeneralFit(xvX, xvY,xvW, Poly_Function, vA, cCovariance_Matrix, dSmin, NULL);
	            
	            for (unsigned int uiDegree = 0; uiDegree < cPoly_Best.GetDegree() + 1; uiDegree++)
	            {
	                long double dA = cPoly_Best.GetCoeff(uiDegree);
//    		        printf("A(%i) = %.17Le\n",uiDegree,vA[uiDegree]);
    		        printf("A(%i) = %.17Le\n",uiDegree,dA);
    		    }
    		    printf("S=%.3e\n",dSmin);
    		    
	        }
	        else
		        printf("Convergence failed\n");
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


	return 0;
}
