#if !defined(AFX_OBJVIEW_H__E815719D_B4C8_4D1E_B28A_6F6699D0E5E5__INCLUDED_)
#define AFX_OBJVIEW_H__E815719D_B4C8_4D1E_B28A_6F6699D0E5E5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ObjView.h : header file
//

#include "IsoMapToolDoc.h"

/////////////////////////////////////////////////////////////////////////////
// CObjView view

class CObjView : public CScrollView
{
protected:
	CObjView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CObjView)

// Attributes
public:	
	CPoint			m_MouseXY;	
	int				m_Dragflag;
	CRect			m_rt;
	CImgDCBlank		m_DCBlank;
	CImgDCBlank		m_DCBack;
// Operations
public:
	CIsoMapToolDoc*			GetDocument();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CObjView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual void OnInitialUpdate();     // first time after construct
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CObjView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CObjView)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

inline CIsoMapToolDoc* CObjView::GetDocument()
   { return (CIsoMapToolDoc*)m_pDocument; }

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OBJVIEW_H__E815719D_B4C8_4D1E_B28A_6F6699D0E5E5__INCLUDED_)
