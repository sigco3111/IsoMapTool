#if !defined(AFX_TILEVIEW_H__ECF91F3D_426C_4612_94FF_2700C8B73C93__INCLUDED_)
#define AFX_TILEVIEW_H__ECF91F3D_426C_4612_94FF_2700C8B73C93__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TileView.h : header file
//

#include "IsoMapToolDoc.h"

/////////////////////////////////////////////////////////////////////////////
// CTileView view

class CTileView : public CScrollView
{
protected:
	CTileView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTileView)

// Attributes
	CPoint			m_MouseXY;		
	CRect			m_rt;
	int				m_Dragflag;
	BOOL			m_MouseUpFlag;

	CImgDCBlank		m_DCBlank;
	CImgDCBlank		m_DCBack;

	BYTE			m_Tile_Arr[MapArrMax_X][MapArrMax_Y];	//타일 인덱스
	
	int				m_Sel_Tile;	//선택한 타일

public:
	CIsoMapToolDoc*		GetDocument();
	void				GetGuide();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTileView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual void OnInitialUpdate();     // first time after construct
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CTileView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CTileView)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//#ifndef _DEBUG  // debug version in SpriteToolView.cpp
inline CIsoMapToolDoc* CTileView::GetDocument()
   { return (CIsoMapToolDoc*)m_pDocument; }
//#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TILEVIEW_H__ECF91F3D_426C_4612_94FF_2700C8B73C93__INCLUDED_)
