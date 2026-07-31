#if !defined(AFX_CONTROLVIEW_H__A3CCB7BB_2604_4244_A312_2738F0C9591B__INCLUDED_)
#define AFX_CONTROLVIEW_H__A3CCB7BB_2604_4244_A312_2738F0C9591B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ControlView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CControlView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "ColorEdit1.h"

class CControlView : public CFormView
{
protected:
	CControlView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CControlView)

// Form Data
public:
	//{{AFX_DATA(CControlView)
	enum { IDD = IDD_FORMVIEW };
	CListBox	m_CtrListObj;
	CColorEdit	m_CtrColorKey;
	int		m_MapSizex_Temp;
	int		m_MapSizey_Temp;
	int		m_TileSizex_Temp;
	int		m_TileSizey_Temp;
	BOOL	m_MapGuideView_Temp;
	BOOL	m_TileGuideView_Temp;
	BOOL	m_TileIndexView;
	BOOL	m_MapIndexView;
	int		m_MoveCouser;
	int		m_FillTile_Start;
	int		m_FillTile_End;
	int		m_Map_Attribute;
	BOOL	m_ChkAddObj_Temp;
	BOOL	m_ShowObjTemp;
	BOOL	m_MLine;
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
	CIsoMapToolDoc*			GetDocument();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CControlView)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CControlView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CControlView)
	afx_msg void OnChangeEditMapsizeX();
	afx_msg void OnChangeEditMapsizeY();
	afx_msg void OnChangeEditTilesizeX();
	afx_msg void OnChangeEditTilesizeY();
	afx_msg void OnChkTileGuide();
	afx_msg void OnChkMapGuide();
	afx_msg void OnChkTileIndexView();
	afx_msg void OnChkMapIndexView();
	afx_msg void OnChangeEditMoveCouser();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnButtonFillOk();
	afx_msg void OnRadioColorkey();
	afx_msg void OnRadioManual();
	afx_msg void OnRadioAp();
	afx_msg void OnRadioAr();
	afx_msg void OnAddObj();
	afx_msg void OnDblclkListObj();
	afx_msg void OnDelObj();
	afx_msg void OnChkAddObj();
	afx_msg void OnChkShowObj();
	afx_msg void OnExportMap();
	afx_msg void OnChkMline();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

inline CIsoMapToolDoc* CControlView::GetDocument()
   { return (CIsoMapToolDoc*)m_pDocument; }

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTROLVIEW_H__A3CCB7BB_2604_4244_A312_2738F0C9591B__INCLUDED_)
