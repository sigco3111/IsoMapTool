// IsoMapTool.h : main header file for the ISOMAPTOOL application
//

#if !defined(AFX_ISOMAPTOOL_H__AA8B5930_C1FE_42AF_B5B6_92A7CBE7C86C__INCLUDED_)
#define AFX_ISOMAPTOOL_H__AA8B5930_C1FE_42AF_B5B6_92A7CBE7C86C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CIsoMapToolApp:
// See IsoMapTool.cpp for the implementation of this class
//

class CIsoMapToolApp : public CWinApp
{
public:
	CIsoMapToolApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIsoMapToolApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CIsoMapToolApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ISOMAPTOOL_H__AA8B5930_C1FE_42AF_B5B6_92A7CBE7C86C__INCLUDED_)
