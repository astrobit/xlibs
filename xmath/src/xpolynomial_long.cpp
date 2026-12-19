#include "xpolynomial.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include <float.h>
#include <malloc.h>
#include <memory.h>
#include <stdlib.h>

#ifndef _min
#define _min(a,b) (a < b)?(a):(b)
#endif

#ifndef _max
#define _max(a,b) (a > b)?(a):(b)
#endif


////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long.cpp
//
//	Source code for xpolynomial_long, as defined in xpolynomial_long.h
//
//	Dependencies:
//		xpolynomial_long.h
//		xcomplex_long.h
//		float.h
//		math.h
//
////////////////////////////////////////////////////////////////////////////////////////




////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Collapse_Degree
//
////////////////////////////////////////////////////////////////////////////////////////
void xpolynomial_long::Collapse_Degree(void)
{
	while (m_lpCoefficients[m_iDegree].dRe == 0 && m_lpCoefficients[m_iDegree].dIm == 0.0 && m_iDegree >= 0)
		m_iDegree--;
	if (m_iDegree < 0)
		m_iDegree = 0;
}


////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Set_Allocated_Memory
//
////////////////////////////////////////////////////////////////////////////////////////

void xpolynomial_long::Set_Allocated_Memory(int a_iDegree)
{
	if (m_iAllocated_Length < (a_iDegree + 1))
	{
		m_iAllocated_Length = (a_iDegree + 1);
		xcomplex_long * lpTemp = (xcomplex_long *)malloc(m_iAllocated_Length * sizeof(xcomplex_long));
		memset(lpTemp,0,(m_iAllocated_Length * sizeof(xcomplex_long)));
		if (m_lpCoefficients)
		{
			memcpy(lpTemp,m_lpCoefficients,(m_iDegree + 1) * sizeof(xcomplex_long));
			free(m_lpCoefficients);
		}
		m_lpCoefficients = lpTemp;
	}
}

////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Copy_Polynomial
//
////////////////////////////////////////////////////////////////////////////////////////

void xpolynomial_long::Copy_Polynomial(const long double * a_lpCoefficients, int a_iDegree)
{
	if (a_lpCoefficients)
	{
		memset(m_lpCoefficients,0,m_iAllocated_Length * sizeof(xcomplex_long));
		for (int uiIndex = 0; uiIndex <= a_iDegree; uiIndex++)
		{
			m_lpCoefficients[uiIndex].dRe = a_lpCoefficients[uiIndex];
			m_lpCoefficients[uiIndex].dIm = 0.0;
		}

		m_iDegree = a_iDegree;
	}
}

////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Copy_Polynomial
//
////////////////////////////////////////////////////////////////////////////////////////

void xpolynomial_long::Copy_Polynomial(const xcomplex_long * a_lpCoefficients, int a_iDegree)
{
	if (a_lpCoefficients)
	{
		memset(m_lpCoefficients,0,m_iAllocated_Length * sizeof(xcomplex_long));
		memcpy(m_lpCoefficients,a_lpCoefficients,(a_iDegree + 1) * sizeof(xcomplex_long));
		m_iDegree = a_iDegree;
	}
}
////////////////////////////////////////////////////////////////////////////////////////
//
//	Constructors
//
////////////////////////////////////////////////////////////////////////////////////////

xpolynomial_long::xpolynomial_long(void)
{
	m_iDegree = 0;
	m_lpCoefficients = NULL;
	m_iAllocated_Length = 0;
	Set_Allocated_Memory(1);
}

xpolynomial_long::xpolynomial_long(const xpolynomial_long &cRHO)
{
	m_iDegree = 0;
	m_lpCoefficients = NULL;
	m_iAllocated_Length = 0;
	Set_Allocated_Memory(cRHO.m_iDegree);
	Copy_Polynomial(cRHO.m_lpCoefficients,cRHO.m_iDegree);
}
xpolynomial_long::xpolynomial_long(const long double * a_lpCoefficients, int a_iDegree)
{
	m_iDegree = 0;
	m_lpCoefficients = NULL;
	m_iAllocated_Length = 0;
	Set_Allocated_Memory(a_iDegree);
	if (a_lpCoefficients)
		Copy_Polynomial(a_lpCoefficients,a_iDegree);
}
xpolynomial_long::xpolynomial_long(const xcomplex_long * a_lpCoefficients, int a_iDegree)
{
	m_iDegree = 0;
	m_lpCoefficients = NULL;
	m_iAllocated_Length = 0;
	Set_Allocated_Memory(a_iDegree);
	if (a_lpCoefficients)
		Copy_Polynomial(a_lpCoefficients,a_iDegree);
}
xpolynomial_long::~xpolynomial_long(void)
{
	m_iDegree = 0;
	m_iAllocated_Length = 0;
	free(m_lpCoefficients);
	m_lpCoefficients = NULL;
}

////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Set
//
////////////////////////////////////////////////////////////////////////////////////////

void xpolynomial_long::Set(const long double * a_lpCoefficients, int a_iDegree)
{
	xpolynomial_long cTemp(a_lpCoefficients,a_iDegree);

	*this = cTemp;
}
////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Set
//
////////////////////////////////////////////////////////////////////////////////////////

void xpolynomial_long::Set(const xcomplex_long * a_lpCoefficients, int a_iDegree)
{
	xpolynomial_long cTemp(a_lpCoefficients,a_iDegree);

	*this = cTemp;
}

////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Set
//
////////////////////////////////////////////////////////////////////////////////////////
void xpolynomial_long::SetCoefficient(const long double &dCoefficient, int iDegree)
{
	if (iDegree >= 0 && iDegree <= m_iDegree)
	{
		m_lpCoefficients[iDegree].dRe = dCoefficient;
		m_lpCoefficients[iDegree].dIm = 0.0;
	}
}
////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Set
//
////////////////////////////////////////////////////////////////////////////////////////
void xpolynomial_long::SetCoefficient(const xcomplex_long &xcCoefficient, int iDegree)
{
	if (iDegree >= 0 && iDegree <= m_iDegree)
	{
		m_lpCoefficients[iDegree] = xcCoefficient;
	}
}

////////////////////////////////////////////////////////////////////////////////////////
//
//	operators    (long double)
//
////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator += (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator += (const long double & dRHO)
{
	m_lpCoefficients[0].dRe += dRHO;
	return *this;
}

////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator -= (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator -= (const long double & dRHO)
{
	m_lpCoefficients[0].dRe -= dRHO;
	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator *= (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator *= (const long double & dRHO)
{
	for (int iIndex = 0; iIndex <= m_iDegree; iIndex++)
	{
		m_lpCoefficients[iIndex].dRe *= dRHO;
		m_lpCoefficients[iIndex].dIm *= dRHO;
	}
	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator /= (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator /= (const long double & dRHO)
{
	for (int iIndex = 0; iIndex <= m_iDegree; iIndex++)
	{
		m_lpCoefficients[iIndex].dRe /= dRHO;
		m_lpCoefficients[iIndex].dIm /= dRHO;
	}
	return *this;
}


////////////////////////////////////////////////////////////////////////////////////////
//
//	operators    (xcomplex_long)
//
////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator += (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator += (const xcomplex_long & dRHO)
{
	m_lpCoefficients[0] += dRHO;
	return *this;
}

////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator -= (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator -= (const xcomplex_long & dRHO)
{
	m_lpCoefficients[0] -= dRHO;
	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator *= (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator *= (const xcomplex_long & dRHO)
{
	for (int iIndex = 0; iIndex <= m_iDegree; iIndex++)
	{
		m_lpCoefficients[iIndex] *= dRHO;
	}
	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator /= (long double)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator /= (const xcomplex_long & dRHO)
{
	for (int iIndex = 0; iIndex <= m_iDegree; iIndex++)
	{
		m_lpCoefficients[iIndex] /= dRHO;
	}
	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//
//	operators    (xpolynomial_long)
//
////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator = (xpolynomial_long)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long &xpolynomial_long::operator = (const xpolynomial_long & cRHO)
{
	Set_Allocated_Memory(cRHO.m_iDegree);

	Copy_Polynomial(cRHO.m_lpCoefficients,cRHO.m_iDegree);

	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator += (xpolynomial_long)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator += (const xpolynomial_long & cRHO)
{
	Set_Allocated_Memory(cRHO.m_iDegree);

	for (int iIndex = 0; iIndex <= cRHO.m_iDegree; iIndex++)
		m_lpCoefficients[iIndex] += cRHO.m_lpCoefficients[iIndex];

	if (cRHO.m_iDegree > m_iDegree)
		m_iDegree = cRHO.m_iDegree;

	Collapse_Degree();
	return *this;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator -= (xpolynomial_long)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator -= (const xpolynomial_long & cRHO)
{
	Set_Allocated_Memory(cRHO.m_iDegree);

	for (int iIndex = 0; iIndex <= cRHO.m_iDegree; iIndex++)
		m_lpCoefficients[iIndex] -= cRHO.m_lpCoefficients[iIndex];

	if (cRHO.m_iDegree > m_iDegree)
		m_iDegree = cRHO.m_iDegree;

	Collapse_Degree();

	return *this;
}

////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::operator *= (xpolynomial_long)
////////////////////////////////////////////////////////////////////////////////////////
xpolynomial_long & xpolynomial_long::operator *= (const xpolynomial_long & cRHO)
{
	xcomplex_long	*lpdTable_Out;
	xcomplex_long	dMult_Curr;
	int iIndex;
	int iIndex2;
	bool	bUse_Out_Table = false;

	Set_Allocated_Memory(m_iDegree + cRHO.m_iDegree);

	if ((m_iDegree + cRHO.m_iDegree + 1) > m_iAllocated_Length)
		bUse_Out_Table = true;

	lpdTable_Out = (xcomplex_long *)malloc((m_iDegree + cRHO.m_iDegree + 1) * sizeof(xcomplex_long));
	if (lpdTable_Out)
	{
		for (iIndex = 0; iIndex <= (m_iDegree + cRHO.m_iDegree); iIndex++)
		{
			lpdTable_Out[iIndex] = xcomplex_long(0.0,0.0);
			for (iIndex2 = 0; iIndex2 <= cRHO.m_iDegree; iIndex2++)
			{
				if ((iIndex - iIndex2) >= 0 && (iIndex - iIndex2) <= m_iDegree)
					dMult_Curr = m_lpCoefficients[iIndex - iIndex2];
				else
					dMult_Curr = xcomplex_long(0.0,0.0);
				lpdTable_Out[iIndex] += (dMult_Curr * cRHO.m_lpCoefficients[iIndex2]);
			}
		}
		Copy_Polynomial(lpdTable_Out,m_iDegree + cRHO.m_iDegree);
		free(lpdTable_Out);
		lpdTable_Out = NULL;
		Collapse_Degree();

	}
	return *this;
}



////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Eval
//
////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::Eval(XCOMLPEX)
////////////////////////////////////////////////////////////////////////////////////////
xcomplex_long xpolynomial_long::Eval(const xcomplex_long &cX, unsigned int iDeriv) const
{
	xcomplex_long cRes(0.0,0.0);
	xcomplex_long cTemp(1.0,0.0);
	long double dDeriv = 1.0;
	for (int iIndex = iDeriv; iIndex <= m_iDegree; iIndex++)
	{
		if (iDeriv > 0)
		{
			dDeriv = iIndex;
			for (unsigned int iIndex2 = 1; iIndex2 < iDeriv; iIndex2++)
				dDeriv *= (iIndex - iIndex2);
		}
		cRes += m_lpCoefficients[iIndex] * cTemp * dDeriv;
		cTemp *= cX;
	}

	return cRes;
}
////////////////////////////////////////////////////////////////////////////////////////
//	xpolynomial_long::Eval(long double)
////////////////////////////////////////////////////////////////////////////////////////
long double xpolynomial_long::Eval(const long double &dX, unsigned int iDeriv) const
{
	xcomplex_long cX(dX,0.0);
	xcomplex_long cRes = Eval(cX,iDeriv);
	return cRes.dRe;
}


////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Normalize
//
////////////////////////////////////////////////////////////////////////////////////////

xcomplex_long xpolynomial_long::Normalize(void)
{
	int iIndex;
	xcomplex_long dDivisor = m_lpCoefficients[m_iDegree];
	if ((dDivisor.dRe != 0.0 || dDivisor.dIm != 0.0) && dDivisor.dRe != 1.0)
	{
		for (iIndex = 0; iIndex <= m_iDegree; iIndex++)
		{
			m_lpCoefficients[iIndex] /= dDivisor;
		}
	}
	return dDivisor;
}

////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::Get_Reduce_Coeff
//
////////////////////////////////////////////////////////////////////////////////////////

long double xpolynomial_long::Get_Reduce_Coeff(void) const
{
	int		iExp_Max = 0;
	int		iExp_Min = 1000;

	for (int iIndex = 0; iIndex <= m_iDegree; iIndex++)
	{
		int iExp_Re;
		int iExp_Im;
		frexp(m_lpCoefficients[iIndex].dRe,&iExp_Re);
		frexp(m_lpCoefficients[iIndex].dIm,&iExp_Im);

		if (iExp_Re > iExp_Max)
			iExp_Max = iExp_Re;
		else if (iExp_Re < iExp_Min)
			iExp_Min = iExp_Re;

		if (iExp_Im > iExp_Max)
			iExp_Max = iExp_Im;
		else if (iExp_Im < iExp_Min)
			iExp_Min = iExp_Im;
	}
	int iExp_Mid = (iExp_Max + iExp_Min) / 2;
	long double dRet = ldexp(1.0,iExp_Mid);
	return dRet;
}


////////////////////////////////////////////////////////////////////////////////////////
//
//	xpolynomial_long::GetMaxCoeff
//
////////////////////////////////////////////////////////////////////////////////////////

long double xpolynomial_long::GetMaxCoeff(void) const
{
	long double dRet = 0.0;
	long double	dMan_Res = 0.0;
	int		iExp_Res = 0;
	for (int iIndex = 0; iIndex <= m_iDegree; iIndex++)
	{
		int iExp_Re;
		int iExp_Im;
		long double dMan_Re;
		long double dMan_Im;
		dMan_Re = frexp(m_lpCoefficients[iIndex].dRe,&iExp_Re);
		dMan_Im = frexp(m_lpCoefficients[iIndex].dIm,&iExp_Im);
		if (iExp_Im > iExp_Re)
		{
			if (iExp_Im > iExp_Res)
			{
				iExp_Res = iExp_Im;
				dMan_Res = dMan_Im;
			}
			else if (fabs(dMan_Im) > fabs(dMan_Res))
			{
				iExp_Res = iExp_Im;
				dMan_Res = dMan_Im;
			}
		}
		else
		{
			if (iExp_Re > iExp_Res)
			{
				iExp_Res = iExp_Re;
				dMan_Res = dMan_Re;
			}
			else if (fabs(dMan_Re) > fabs(dMan_Res))
			{
				iExp_Res = iExp_Re;
				dMan_Res = dMan_Re;
			}
		}
	}
	dRet = ldexp(dMan_Res,iExp_Res);
	return dRet;
}

unsigned int xpolynomial_long::Get_Trivial_Zeros(void) const
{
	unsigned int uiCount = 0;
	for (unsigned int uiIndex = 0; uiIndex < (unsigned int)m_iDegree; uiIndex++)
	{
		if (m_lpCoefficients[uiIndex].dRe == 0.0 && m_lpCoefficients[uiIndex].dIm == 0.0)
			uiCount++;
		else
			uiIndex = m_iDegree;
	}
	return uiCount;
}

unsigned int xpolynomial_long::Trivial_Divide(unsigned int uiDegree)
{
	unsigned int uiMaxDivide = Get_Trivial_Zeros();
	unsigned int uiRet = 0;
	unsigned int uiShift = uiDegree;
	if (uiDegree > uiMaxDivide)
	{
		uiRet = uiDegree - uiMaxDivide;
		uiShift = uiMaxDivide;
	}

	unsigned int uiNumToMove = (m_iDegree - uiShift + 1);
	memmove(m_lpCoefficients,&m_lpCoefficients[uiShift],(uiNumToMove * sizeof(xcomplex_long)));
	m_iDegree -= uiShift;
	return uiRet;
}
void xpolynomial_long::Trivial_Multiply(unsigned int uiDegree)
{
	if ((unsigned int)(m_iDegree + uiDegree) > (unsigned int)m_iAllocated_Length)
	{
		xcomplex_long *lpNew = (xcomplex_long *)malloc((m_iDegree + uiDegree + 1) * sizeof(xcomplex_long));
		memset(lpNew,0,(uiDegree * sizeof(xcomplex_long)));
		memcpy(&lpNew[uiDegree],m_lpCoefficients,(m_iDegree * sizeof(xcomplex_long)));
		free(m_lpCoefficients);
		m_lpCoefficients = lpNew;
		m_iAllocated_Length = (m_iDegree + uiDegree + 1);
	}
	else
	{
		memmove(&m_lpCoefficients[uiDegree],m_lpCoefficients,(m_iDegree * sizeof(xcomplex_long)));
		memset(m_lpCoefficients,0,(uiDegree * sizeof(xcomplex_long)));
	}
	m_iDegree += uiDegree;
}

xcomplex_long	xpolynomial_long::Synthetic_Division(const xcomplex_long & xcRoot)
{
	xcomplex_long	xcRes = m_lpCoefficients[m_iDegree];
	if (m_iDegree > 0)
	{
		m_lpCoefficients[m_iDegree] = xcomplex_long(0.0,0.0);
		for (unsigned int uiIndex = m_iDegree - 1; uiIndex < (unsigned int)m_iDegree; uiIndex--)
		{
			xcomplex_long	xcRHO = xcRes * xcRoot;
			xcomplex_long	xcTemp = m_lpCoefficients[uiIndex] + xcRHO;
			m_lpCoefficients[uiIndex] = xcRes;
			xcRes = xcTemp;
		}
		m_iDegree--;
	}
	return xcRes;
}


