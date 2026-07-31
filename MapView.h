#if !defined(AFX_MAPVIEW_H__0C3C6471_DB86_4A42_9758_AC2524E79C71__INCLUDED_)
#define AFX_MAPVIEW_H__0C3C6471_DB86_4A42_9758_AC2524E79C71__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MapView.h : header file
//

#include "IsoMapToolDoc.h"
#include "TileView.h"
/////////////////////////////////////////////////////////////////////////////
// CMapView view

class CMapView : public CScrollView
{
protected:
	CMapView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CMapView)

// Attributes
public:
	CPoint			m_MouseXY;	
	int				m_Dragflag;
	CRect			m_rt;
	CImgDCBlank		m_DCBlank;
	CImgDCBlank		m_DCBack;
	CImgDCBlank		m_TranDCBack;

	BOOL			m_flag_LButton;
	int				m_Sel_Tile;
// Operations
public:
	CIsoMapToolDoc*		GetDocument();
	void				GetGuide(CTileView*	TileView);	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMapView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual void OnInitialUpdate();     // first time after construct
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CMapView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CMapView)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

inline CIsoMapToolDoc* CMapView::GetDocument()
   { return (CIsoMapToolDoc*)m_pDocument; }

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAPVIEW_H__0C3C6471_DB86_4A42_9758_AC2524E79C71__INCLUDED_)
