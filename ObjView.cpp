// ObjView.cpp : implementation file
//

#include "stdafx.h"
#include "IsoMapTool.h"
#include "MainFrm.h"

#include "MapView.h"
#include "TileView.h"
#include "ObjView.h"
#include "ControlView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CObjView

IMPLEMENT_DYNCREATE(CObjView, CScrollView)

CObjView::CObjView()
{
}

CObjView::~CObjView()
{
}


BEGIN_MESSAGE_MAP(CObjView, CScrollView)
	//{{AFX_MSG_MAP(CObjView)
		ON_WM_HSCROLL()
		ON_WM_VSCROLL()
		ON_WM_SIZE()
	ON_WM_SETCURSOR()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CObjView drawing

void CObjView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: calculate the total size of this view
	sizeTotal.cx = sizeTotal.cy = 100;

	SIZE Page ;
	Page.cx = Page.cy = 100;
	SIZE Line ;
	Line.cx = Line.cy = 10;

	CRect rect;
	GetClientRect(&rect);
	//CSize STViewsize(rect.Width(),rect.Height());
	CSize STViewsize(1024, 768);

	CDC* pdc = GetDC();
	if(!m_DCBlank.IsDataSetted())
	{
		m_DCBlank.CreateDC(pdc,STViewsize);
		ReleaseDC(pdc);
	}
	CDC* pdc2 = GetDC();
	if(!m_DCBack.IsDataSetted())
	{
		m_DCBack.CreateDC(pdc2,STViewsize);
		ReleaseDC(pdc2);
	}

	SetScrollSizes(MM_TEXT, sizeTotal);
}

void CObjView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
	//////////////////////////////////////////////////////// CView 객체 받아 오기......
	CMapView*		MapView;
	CTileView*		TileView;
	CObjView*		ObjView;
	CControlView*	ControlView;
	POSITION pos = GetDocument()->GetFirstViewPosition();
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CMapView)))
		{
			MapView = (CMapView*)p;				
		}
	}
	pos = GetDocument()->GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CTileView)))
		{
			TileView = (CTileView*)p;				
		}
	}
	pos = GetDocument()->GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CObjView)))
		{
			ObjView = (CObjView*)p;				
		}
	}
	pos = GetDocument()->GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CControlView)))
		{
			ControlView = (CControlView*)p;				
		}
	}
	////////////////////////////////////////////////////////
	// TODO: add draw code here
	if(GetDocument()->m_ObjLoad)
	{		
		m_DCBlank.BitBlt(0, 0, m_DCBack.GetWidth(), m_DCBack.GetHeight(), &m_DCBack,0,0,SRCCOPY);		
		m_DCBlank.StretchBlt( 0, 0, 
				GetDocument()->m_Obj_BMP.GetWidth(), 
				GetDocument()->m_Obj_BMP.GetHeight(),				
				&GetDocument()->m_Obj_BMP, 
				0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT),
				GetDocument()->m_Obj_BMP.GetWidth(), 
				GetDocument()->m_Obj_BMP.GetHeight(), SRCCOPY );
		
		CPen Pen(PS_SOLID, 1, RGB(0,255,0));
		CPen *OldPen;
		OldPen = (CPen*)m_DCBlank.SelectObject(&Pen);	
		m_DCBlank.SetTextColor(RGB(200,200,200));
		m_DCBlank.SetBkMode(TRANSPARENT);

		CBrush brush, *Oldbrush;
		LOGBRUSH logbs;
		logbs.lbStyle = BS_NULL;
		logbs.lbHatch = NULL;
		logbs.lbColor = NULL;
		brush.CreateBrushIndirect(&logbs);
		Oldbrush = (CBrush*)m_DCBlank.SelectObject(&brush);

		CRect temp_rt;
		temp_rt.left	= (m_rt.left	- GetScrollPos(SB_HORZ));
		temp_rt.top		= (m_rt.top		- GetScrollPos(SB_VERT));
		temp_rt.right	= (m_rt.right	- GetScrollPos(SB_HORZ));
		temp_rt.bottom	= (m_rt.bottom	- GetScrollPos(SB_VERT));

		m_DCBlank.Rectangle(&temp_rt);

		if(GetDocument()->m_ObjList.GetCount() > 0)
		{
			CPen *OldPen2;
			CPen Pen2(PS_SOLID, 1, RGB(255,255,0));
			OldPen2 = (CPen*)m_DCBlank.SelectObject(&Pen2);
			CBrush brush2, *Oldbrush2;
			LOGBRUSH logbs2;
			logbs2.lbStyle = BS_NULL;
			logbs2.lbHatch = NULL;
			logbs2.lbColor = NULL;
			brush2.CreateBrushIndirect(&logbs2);
			Oldbrush2 = (CBrush*)m_DCBlank.SelectObject(&brush2);
			
			POSITION pos = GetDocument()->m_ObjList.GetHeadPosition();
			CPoint Temp_pt;

			WORD count[OBJ_MAX+1];
			WORD temp=0;
			while(pos)
			{			
				ObjNode* rt = (ObjNode*)(GetDocument()->m_ObjList.GetNext(pos));
				m_DCBlank.SetBkMode(TRANSPARENT);
				CRect temp_rt;			
				
				temp_rt.left	= rt->SorRt.left-GetScrollPos(SB_HORZ);
				temp_rt.top		= rt->SorRt.top-GetScrollPos(SB_VERT);
				temp_rt.right	= rt->SorRt.right-GetScrollPos(SB_HORZ);
				temp_rt.bottom	= rt->SorRt.bottom-GetScrollPos(SB_VERT);
				
				m_DCBlank.Rectangle(&temp_rt);

				char ch[5];				
				count[temp] = rt->Type;
				wsprintf(ch, "%d", count[temp]);
				m_DCBlank.TextOut(temp_rt.left+1, temp_rt.top+1, ch);
			}

			m_DCBlank.SelectObject(Oldbrush2);
			m_DCBlank.SelectObject(OldPen2);
		}		
		
		m_DCBlank.SelectObject(Oldbrush);
		m_DCBlank.SelectObject(OldPen);
		///////////////////////////////////////////////////////////////		Flip
		pDC->BitBlt(0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT),
			m_DCBlank.GetWidth(),
			m_DCBlank.GetHeight(), &m_DCBlank,0,0,SRCCOPY);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CObjView diagnostics

#ifdef _DEBUG
void CObjView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CObjView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CObjView message handlers

void CObjView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	GetClientRect(&rect);
	CSize STVsize(rect.Width(),rect.Height());
	CDC* pdc2 = GetDC();
	m_DCBack.ReleaseImgBlankDC();
	m_DCBack.CreateDC(pdc2,STVsize);	
	ReleaseDC(pdc2);
		
	Invalidate(0);
	CScrollView::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CObjView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	GetClientRect(&rect);
	CSize STVsize(rect.Width(),rect.Height());	
	CDC* pdc2 = GetDC();
	m_DCBack.ReleaseImgBlankDC();
	m_DCBack.CreateDC(pdc2,STVsize);	
	ReleaseDC(pdc2);
	
	Invalidate(0);
	CScrollView::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CObjView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here

	if(GetDocument()->m_ObjLoad)
	{
		CRect rect;
		GetClientRect(&rect);
		CSize STVsize(rect.Width(),rect.Height());
		
		CDC* pdc = GetDC();
		m_DCBlank.ReleaseImgBlankDC();
		m_DCBlank.CreateDC(pdc,STVsize);
		ReleaseDC(pdc);
	
		CDC* pdc2 = GetDC();
		m_DCBack.ReleaseImgBlankDC();
		m_DCBack.CreateDC(pdc2,STVsize);
		ReleaseDC(pdc2);

		CSize sizeTotal;
		SIZE Page ;
		SIZE Line ;

		sizeTotal.cx = GetDocument()->m_Obj_BMP.GetWidth();
		sizeTotal.cy = GetDocument()->m_Obj_BMP.GetHeight();
			
		Page.cx = 50;
		Page.cy = 50;
		
		Line.cx = 1;
		Line.cy = 1;

		SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);
	}
}

BOOL CObjView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	/*HCURSOR	hCursor;
	hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR1);
	SetCursor(hCursor);
	return 1;*/
	return CView::OnSetCursor(pWnd, nHitTest, message);	
}

void CObjView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_MouseXY = point;
	Invalidate(0);
	CScrollView::OnMouseMove(nFlags, point);
}

void CObjView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(GetDocument()->m_ObjLoad)
	{
		m_rt.left = m_MouseXY.x+GetScrollPos(SB_HORZ);
		m_rt.top = m_MouseXY.y+GetScrollPos(SB_VERT);
		m_rt.right = m_MouseXY.x+GetScrollPos(SB_HORZ);
		m_rt.bottom = m_MouseXY.y+GetScrollPos(SB_VERT);
		m_Dragflag = 1;
	}
	CScrollView::OnLButtonDown(nFlags, point);
}

void CObjView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	//////////////////////////////////////////////////////// CView 객체 받아 오기......
	CMapView*		MapView;
	CTileView*		TileView;
	CObjView*		ObjView;
	CControlView*	ControlView;
	POSITION pos = GetDocument()->GetFirstViewPosition();
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CMapView)))
		{
			MapView = (CMapView*)p;				
		}
	}
	pos = GetDocument()->GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CTileView)))
		{
			TileView = (CTileView*)p;				
		}
	}
	pos = GetDocument()->GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CObjView)))
		{
			ObjView = (CObjView*)p;				
		}
	}
	pos = GetDocument()->GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CControlView)))
		{
			ControlView = (CControlView*)p;				
		}
	}
	////////////////////////////////////////////////////////
	// TODO: Add your message handler code here and/or call default

	if(GetDocument()->m_ObjLoad && m_Dragflag==1)
	{
		switch(GetDocument()->m_Radio_Flag) {
		case 0:
			{
				COLORREF tempkey = GetDocument()->m_Obj_BMP.GetPixel(m_MouseXY);				
				GetDocument()->m_B = (BYTE)(tempkey >> 16);
				GetDocument()->m_G = (BYTE)((tempkey << 16)>>24);
				GetDocument()->m_R = (BYTE)((tempkey << 24)>>24);

				CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
				CString strText;
				strText.Format("컬러키 : R = %d, G = %d, B = %d", GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B);
				pFrame->m_wndStatusBar.SetPaneText(3, strText);
				
				ControlView->m_CtrColorKey.SetColor(GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B);
				ControlView->m_CtrColorKey.Invalidate(1);

				CRect rect;
				GetClientRect(&rect);
				CSize STVsize(rect.Width(),rect.Height());
				CDC* pdc2 = GetDC();
				m_DCBack.ReleaseImgBlankDC();
				m_DCBack.CreateDC(pdc2,STVsize);
				ReleaseDC(pdc2);
			}
			break;
		case 1:		//수동선택
			{
				m_rt.right = m_MouseXY.x+GetScrollPos(SB_HORZ);
				m_rt.bottom = m_MouseXY.y+GetScrollPos(SB_VERT);
				ObjView->Invalidate();
			}
			break;
		case 2:		//Point 자동 선택
			{
				CPoint Temp_pt;
				Temp_pt.x = m_MouseXY.x+GetScrollPos(SB_HORZ);
				Temp_pt.y = m_MouseXY.y+GetScrollPos(SB_VERT);
				
				COLORREF tempkey = GetDocument()->m_Obj_BMP.GetPixel(Temp_pt);
				COLORREF sorkey=0;
				sorkey = (COLORREF)(GetDocument()->m_R<<16)
						|(COLORREF)(GetDocument()->m_G<<8)
						|(COLORREF)(GetDocument()->m_B);

				if(tempkey != sorkey)
				{
					m_rt = GetDocument()->m_Obj_BMP.GetImgBoundaryFromPoint(Temp_pt,
						RGB(GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B));
					ObjView->Invalidate();
				}
			}
			break;
		case 3:		//Rect 자동 선택
			{
				m_rt.right = m_MouseXY.x+GetScrollPos(SB_HORZ);
				m_rt.bottom = m_MouseXY.y+GetScrollPos(SB_VERT);				
				
				m_rt = GetDocument()->m_Obj_BMP.GetImgBoundaryFromRect(m_rt, 
					RGB(GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B));					
				ObjView->Invalidate();
			}
			break;
		}
	}

	CScrollView::OnLButtonUp(nFlags, point);
}
