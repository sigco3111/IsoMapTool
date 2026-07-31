// TileView.cpp : implementation file
//

#include "stdafx.h"
#include "IsoMapTool.h"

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
// CTileView

IMPLEMENT_DYNCREATE(CTileView, CScrollView)

CTileView::CTileView()
{
	m_rt=0;
	m_MouseXY=0;
	m_Dragflag=0;
	m_MouseUpFlag = 1;
}

CTileView::~CTileView()
{
}


BEGIN_MESSAGE_MAP(CTileView, CScrollView)
	//{{AFX_MSG_MAP(CTileView)
		ON_WM_HSCROLL()
		ON_WM_VSCROLL()
		ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTileView drawing

void CTileView::OnInitialUpdate()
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

void CTileView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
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
	if(GetDocument()->m_TileLoad)
	{
		//m_DCBlank.BitBlt(0, 0, m_DCBack.GetWidth(), m_DCBack.GetHeight(), &m_DCBack,0,0,SRCCOPY);
		RECT trt={0, 0, GetDocument()->m_Tile_BMP.GetWidth(), GetDocument()->m_Tile_BMP.GetHeight()};
		POINT pt={0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT)};
		GetDocument()->m_Tile_BMP.DrawTransparent(&m_DCBack, trt, pt, RGB(GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B));
		
		m_DCBlank.BitBlt(0, 0, m_DCBack.GetWidth(), m_DCBack.GetHeight(), &m_DCBack,0,0,SRCCOPY);
		m_DCBlank.StretchBlt( 0, 0, 1, 1, &m_DCBack, 0, 0,
				GetDocument()->m_Tile_BMP.GetWidth(), 
				GetDocument()->m_Tile_BMP.GetHeight(), SRCCOPY );
		
		if(GetDocument()->m_TileGuideView)	GetGuide();
		
		CPen Pen(PS_SOLID, 1, RGB(255,0,255));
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

		m_DCBlank.SelectObject(Oldbrush);
		m_DCBlank.SelectObject(OldPen);	
		
		///////////////////////////////////////////////////////////////		Flip
		pDC->BitBlt(0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT),
			m_DCBlank.GetWidth(),
			m_DCBlank.GetHeight(), &m_DCBlank,0,0,SRCCOPY);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CTileView diagnostics

#ifdef _DEBUG
void CTileView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CTileView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTileView message handlers

void CTileView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

void CTileView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

void CTileView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here

	if(GetDocument()->m_TileLoad)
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

		sizeTotal.cx = GetDocument()->m_Tile_BMP.GetWidth();
		sizeTotal.cy = GetDocument()->m_Tile_BMP.GetHeight();
			
		Page.cx = 50;
		Page.cy = 50;
		
		Line.cx = 1;
		Line.cy = 1;

		SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);
	}
}

void CTileView::GetGuide()
{
	int i, j, width, height, tempint=0;
	char temp[10];
		
	width  = GetDocument()->m_Tile_BMP.GetWidth() / GetDocument()->m_TileSizeX;
	height = GetDocument()->m_Tile_BMP.GetHeight() / GetDocument()->m_TileSizeY;
		
	CPen Pen(PS_SOLID, 1, RGB(0,255,0));
	CPen *OldPen;
	OldPen = (CPen*)m_DCBlank.SelectObject(&Pen);	
	m_DCBlank.SetTextColor(RGB(200,200,200));
	m_DCBlank.SetBkMode(TRANSPARENT);
	
	for(i=0; i<width+2; i++)
	{
		m_DCBlank.MoveTo(i*GetDocument()->m_TileSizeX-GetScrollPos(SB_HORZ), 0-GetScrollPos(SB_VERT));
		m_DCBlank.LineTo(i*GetDocument()->m_TileSizeX-GetScrollPos(SB_HORZ), GetDocument()->m_Tile_BMP.GetHeight()-GetScrollPos(SB_VERT));
	}
	for(j=0; j<height+1; j++)
	{
		m_DCBlank.MoveTo(0-GetScrollPos(SB_HORZ), GetDocument()->m_TileSizeY*j-GetScrollPos(SB_VERT));
		m_DCBlank.LineTo(GetDocument()->m_Tile_BMP.GetWidth()-GetScrollPos(SB_HORZ), GetDocument()->m_TileSizeY*j-GetScrollPos(SB_VERT));
	}

	for(i = 0; i < height; i++)
	{	
		for(j = 0; j < width; j++)
		{
			m_Tile_Arr[j][i] = tempint;
			if(GetDocument()->m_TIndexView)
			{
				wsprintf(temp, "%d", tempint);
				m_DCBlank.TextOut((j * GetDocument()->m_TileSizeX)-GetScrollPos(SB_HORZ), 
					(i * GetDocument()->m_TileSizeY)-GetScrollPos(SB_VERT), temp);				
			}			
			tempint++;
		}
	}
	m_DCBlank.SelectObject(OldPen);
}

void CTileView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_MouseXY = point;
	CScrollView::OnMouseMove(nFlags, point);
}

void CTileView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(GetDocument()->m_Tile_BMP)
	{
		m_rt.left = point.x+GetScrollPos(SB_HORZ);
		m_rt.top = point.y+GetScrollPos(SB_VERT);
		m_rt.right = point.x+GetScrollPos(SB_HORZ);
		m_rt.bottom = point.y+GetScrollPos(SB_VERT);
		m_MouseUpFlag = 0;
	}
	CScrollView::OnLButtonDown(nFlags, point);
}

void CTileView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
		
	if(GetDocument()->m_Tile_BMP)
	{
		m_rt.left   = ((m_rt.left    / GetDocument()->m_TileSizeX) * GetDocument()->m_TileSizeX);
		m_rt.top    = ((m_rt.top     / GetDocument()->m_TileSizeY) * GetDocument()->m_TileSizeY);
		m_rt.right  = (((m_rt.right  / GetDocument()->m_TileSizeX) * GetDocument()->m_TileSizeX) + GetDocument()->m_TileSizeX);
		m_rt.bottom = (((m_rt.bottom / GetDocument()->m_TileSizeY) * GetDocument()->m_TileSizeY) + GetDocument()->m_TileSizeY);
		
		m_Dragflag=0;
		m_MouseUpFlag = 1;

		m_Sel_Tile = m_Tile_Arr[((m_rt.left) / GetDocument()->m_TileSizeX)][((m_rt.top) / GetDocument()->m_TileSizeY)];
	}
	Invalidate(1);

	CScrollView::OnLButtonUp(nFlags, point);
}
