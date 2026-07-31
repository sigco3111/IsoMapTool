// MapView.cpp : implementation file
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
// CMapView

IMPLEMENT_DYNCREATE(CMapView, CScrollView)

CMapView::CMapView()
{
	m_Sel_Tile = 0;
	m_flag_LButton = 0;
}

CMapView::~CMapView()
{
}


BEGIN_MESSAGE_MAP(CMapView, CScrollView)
	//{{AFX_MSG_MAP(CMapView)
		ON_WM_HSCROLL()
		ON_WM_VSCROLL()
		ON_WM_SIZE()
	ON_WM_SETCURSOR()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_RBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMapView drawing

void CMapView::OnInitialUpdate()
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

	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: calculate the total size of this view
	sizeTotal.cx = GetDocument()->m_MapSizeX*GetDocument()->m_TileSizeX;
	sizeTotal.cy = GetDocument()->m_MapSizeY*GetDocument()->m_TileSizeY;

	SIZE Page ;
	Page.cx = Page.cy = 100;
	SIZE Line ;
	Line.cx = Line.cy = 10;

	CRect rect;
	GetClientRect(&rect);
	CSize STViewsize(rect.Width(),rect.Height());	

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
	CDC* pdc3 = GetDC();
	if(!m_TranDCBack.IsDataSetted())
	{
		m_TranDCBack.CreateDC(pdc3,STViewsize);
		ReleaseDC(pdc3);
	}

	SetScrollSizes(MM_TEXT, sizeTotal);

	ControlView->m_CtrListObj.SetCurSel(0);
}

void CMapView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();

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
		//RECT trt={0, 0, GetDocument()->m_Tile_BMP.GetWidth(), GetDocument()->m_Tile_BMP.GetHeight()};
		//POINT pt={0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT)};
		//GetDocument()->m_Tile_BMP.DrawTransparent(&m_DCBack, trt, pt, RGB(GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B));
		
		m_DCBlank.BitBlt(0, 0, m_DCBack.GetWidth(), m_DCBack.GetHeight(), &m_DCBack,0,0,SRCCOPY);
		
		GetGuide(TileView);
		
		////////////////////////////////////////////////////////////	커서
		CPen Pen(PS_SOLID, 1, RGB(255,0,255));
		CPen *OldPen;
		OldPen = (CPen*)m_DCBlank.SelectObject(&Pen);	
		m_DCBlank.SetTextColor(RGB(200,200,200));
		m_DCBlank.SetBkMode(TRANSPARENT);
		
		int mw, mh, htw, hth, i, j;
		
		htw = (GetDocument()->m_TileSizeX)>>1;
		hth = (GetDocument()->m_TileSizeY)>>1;
		i = GetDocument()->m_MapCouserX;
		j = GetDocument()->m_MapCouserY;
		
		int fl_editx = (GetDocument()->m_TileSizeX>>1)*(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY)*-1;

		mw = ((i-j)*(GetDocument()->m_TileSizeX>>1))-GetScrollPos(SB_HORZ)+(GetDocument()->m_TileSizeX>>1)*GetDocument()->m_MapSizeX+fl_editx;
		mh = ((j+i)*(GetDocument()->m_TileSizeY>>1))-GetScrollPos(SB_VERT);
		
		m_DCBlank.MoveTo(mw, mh);
		m_DCBlank.LineTo(mw+htw, hth+mh);
		m_DCBlank.LineTo(mw, mh+GetDocument()->m_TileSizeY);
		m_DCBlank.LineTo(mw-htw, mh+hth);
		m_DCBlank.LineTo(mw, mh);

		m_DCBlank.SelectObject(OldPen);
		///////////////////////////////////////////////////////////////		Flip
		pDC->BitBlt(0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT),
			m_DCBlank.GetWidth(),
			m_DCBlank.GetHeight(), &m_DCBlank,0,0,SRCCOPY);
		
		CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
		CString strText;
		strText.Format("남은 오브젝트 : %d/%d", OBJ_MAX-GetDocument()->m_ObjHeadList.GetCount(), OBJ_MAX);
		pFrame->m_wndStatusBar.SetPaneText(2, strText);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CMapView diagnostics

#ifdef _DEBUG
void CMapView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CMapView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMapView message handlers

void CMapView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	GetClientRect(&rect);
	CSize STVsize(rect.Width(),rect.Height());
	
	CDC* pdc2 = GetDC();
	m_DCBack.ReleaseImgBlankDC();
	m_DCBack.CreateDC(pdc2,STVsize);	
	ReleaseDC(pdc2);

	CDC* pdc3 = GetDC();
	m_TranDCBack.ReleaseImgBlankDC();
	m_TranDCBack.CreateDC(pdc3,STVsize);
	ReleaseDC(pdc3);
		
	Invalidate(0);
	CScrollView::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CMapView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	GetClientRect(&rect);
	CSize STVsize(rect.Width(),rect.Height());	
	
	CDC* pdc2 = GetDC();
	m_DCBack.ReleaseImgBlankDC();
	m_DCBack.CreateDC(pdc2,STVsize);	
	ReleaseDC(pdc2);

	CDC* pdc3 = GetDC();
	m_TranDCBack.ReleaseImgBlankDC();
	m_TranDCBack.CreateDC(pdc3,STVsize);
	ReleaseDC(pdc3);
	
	Invalidate(0);
	CScrollView::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CMapView::OnSize(UINT nType, int cx, int cy) 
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

		CDC* pdc3 = GetDC();
		m_TranDCBack.ReleaseImgBlankDC();
		m_TranDCBack.CreateDC(pdc3,STVsize);
		ReleaseDC(pdc3);

		CSize sizeTotal;
		SIZE Page ;
		SIZE Line ;

		int fl_editx = (GetDocument()->m_TileSizeX>>1)*(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY)*-1;
		int fl_edity = (GetDocument()->m_TileSizeY>>1)*abs(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY);

		sizeTotal.cx = GetDocument()->m_MapSizeX*GetDocument()->m_TileSizeX+fl_editx;
		sizeTotal.cy = GetDocument()->m_MapSizeY*GetDocument()->m_TileSizeY+fl_edity;
			
		Page.cx = 50;
		Page.cy = 50;
		
		Line.cx = 1;
		Line.cy = 1;

		SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);
	}
}

void CMapView::GetGuide(CTileView*	TileView)
{
	int i, j, tempint;
	int mw, mh, htw, hth;
	int width, height;

	char temp[10];
	
	htw = (GetDocument()->m_TileSizeX)>>1;
	hth = (GetDocument()->m_TileSizeY)>>1;
	
	CPen Pen(PS_SOLID, 1, RGB(0,255,0));
	CPen *OldPen;
	OldPen = (CPen*)m_DCBlank.SelectObject(&Pen);	
	m_DCBlank.SetTextColor(RGB(200,200,200));
	m_DCBlank.SetBkMode(TRANSPARENT);

	/*RECT trt={0, 0, GetDocument()->m_Tile_BMP.GetWidth(), GetDocument()->m_Tile_BMP.GetHeight()};
	//POINT pt={0+GetScrollPos(SB_HORZ), 0+GetScrollPos(SB_VERT)};
	//POINT pt={GetDocument()->m_Tile_BMP.GetWidth()*-1, GetDocument()->m_Tile_BMP.GetHeight()*-1};
	POINT pt={0,0};
	GetDocument()->m_Tile_BMP.DrawTransparent(&m_DCBack, trt, pt, RGB(GetDocument()->m_R, GetDocument()->m_G, GetDocument()->m_B));*/
	
	tempint=0;
	
	width  = GetDocument()->m_Tile_BMP.GetWidth() / GetDocument()->m_TileSizeX;
	height = GetDocument()->m_Tile_BMP.GetHeight() / GetDocument()->m_TileSizeY;
	
	int fl_editx = (GetDocument()->m_TileSizeX>>1)*(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY)*-1;
	
	for(j=0; j<GetDocument()->m_MapSizeY; j++)
	{
		for(i=0; i<GetDocument()->m_MapSizeX; i++)
		{
			//mw = (i*GetDocument()->m_TileSizeX+(j&1)*(GetDocument()->m_TileSizeX>>1))-GetScrollPos(SB_HORZ);
			//mh = (j*(GetDocument()->m_TileSizeY>>1))-(GetDocument()->m_TileSizeY>>1)-GetScrollPos(SB_VERT);
			mw = ((i-j)*(GetDocument()->m_TileSizeX>>1))-GetScrollPos(SB_HORZ)+(GetDocument()->m_TileSizeX>>1)*GetDocument()->m_MapSizeX+fl_editx;
			mh = ((j+i)*(GetDocument()->m_TileSizeY>>1))-GetScrollPos(SB_VERT);

			m_DCBlank.StretchBlt(
				mw-(GetDocument()->m_TileSizeX>>1), mh,
				GetDocument()->m_TileSizeX,
				GetDocument()->m_TileSizeY,
				//&m_DCBack,
				&TileView->m_DCBack,
				((GetDocument()->m_MapArr[j][i]%width)*GetDocument()->m_TileSizeX)-TileView->GetScrollPos(SB_HORZ), 
				((GetDocument()->m_MapArr[j][i]/width)*GetDocument()->m_TileSizeY)-TileView->GetScrollPos(SB_VERT),
				GetDocument()->m_TileSizeX,
				GetDocument()->m_TileSizeY, SRCPAINT );
			
			if(GetDocument()->m_MapGuideView)
			{
				m_DCBlank.MoveTo(mw, mh);
				m_DCBlank.LineTo(mw+htw, hth+mh);
				m_DCBlank.LineTo(mw, mh+GetDocument()->m_TileSizeY);
				m_DCBlank.LineTo(mw-htw, mh+hth);
				m_DCBlank.LineTo(mw, mh);
			}
			if(GetDocument()->m_MIndexView)
			{
				wsprintf(temp, "%d", tempint);
				m_DCBlank.TextOut(mw, mh, temp);
				tempint++;
			}
			
			if(GetDocument()->m_MLine)	//테스트 라인
			{
				//int editline = -16;
				//int mwtest = (i*(GetDocument()->m_TileSizeX>>1)+(j&1)*(GetDocument()->m_TileSizeX>>2))-GetScrollPos(SB_HORZ)+editline;
				//int mhtest = (j*(GetDocument()->m_TileSizeY>>2))-(GetDocument()->m_TileSizeY>>2)-GetScrollPos(SB_VERT)+editline;
				
				//m_DCBlank.MoveTo(mwtest, mhtest);
				//m_DCBlank.LineTo(mwtest+(htw>>1), (hth>>1)+mhtest);
				//m_DCBlank.LineTo(mwtest, mhtest+(GetDocument()->m_TileSizeY>>1));
				//m_DCBlank.LineTo(mwtest-(htw>>1), mhtest+(hth>>1));
				//m_DCBlank.LineTo(mwtest, mhtest);//////////////////	1/2

				//int editline = -8;
				//int mwtest = (i*(GetDocument()->m_TileSizeX>>2)+(j&1)*(GetDocument()->m_TileSizeX>>3))-GetScrollPos(SB_HORZ)+editline;
				//int mhtest = (j*(GetDocument()->m_TileSizeY>>3))-(GetDocument()->m_TileSizeY>>3)-GetScrollPos(SB_VERT)+editline;
				
				//m_DCBlank.MoveTo(mwtest, mhtest);
				//m_DCBlank.LineTo(mwtest+(htw>>2), (hth>>2)+mhtest);
				//m_DCBlank.LineTo(mwtest, mhtest+(GetDocument()->m_TileSizeY>>2));
				//m_DCBlank.LineTo(mwtest-(htw>>2), mhtest+(hth>>2));
				//m_DCBlank.LineTo(mwtest, mhtest);//////////////////	1/4

				//int editline = -4;
				//int mwtest = (i*(GetDocument()->m_TileSizeX>>3)+(j&1)*(GetDocument()->m_TileSizeX>>4))-GetScrollPos(SB_HORZ)+editline;
				//int mhtest = (j*(GetDocument()->m_TileSizeY>>4))-(GetDocument()->m_TileSizeY>>4)-GetScrollPos(SB_VERT)+editline;
				
				//m_DCBlank.MoveTo(mwtest, mhtest);
				//m_DCBlank.LineTo(mwtest+(htw>>3), (hth>>3)+mhtest);
				//m_DCBlank.LineTo(mwtest, mhtest+(GetDocument()->m_TileSizeY>>3));
				//m_DCBlank.LineTo(mwtest-(htw>>3), mhtest+(hth>>3));
				//m_DCBlank.LineTo(mwtest, mhtest);
			}
		}
	}

	if(GetDocument()->m_ShowObj)
	{
		POSITION pos = GetDocument()->m_ObjHeadList.GetHeadPosition();
		while(pos)
		{
			ObjHead* ListNode = (ObjHead*)GetDocument()->m_ObjHeadList.GetNext(pos);
			m_DCBlank.StretchBlt( 
				//ListNode->x-(ListNode->SorRt.Width()>>1)-GetScrollPos(SB_HORZ),
				//ListNode->y-ListNode->SorRt.Height()-GetScrollPos(SB_VERT),
				ListNode->x-GetScrollPos(SB_HORZ),
				ListNode->y-GetScrollPos(SB_VERT),
				ListNode->SorRt.Width(),
				ListNode->SorRt.Height(),
				&GetDocument()->m_Obj_BMP, 
				ListNode->SorRt.left, ListNode->SorRt.top,
				ListNode->SorRt.Width(), 
				ListNode->SorRt.Height(), SRCCOPY );
		}
	}

	m_DCBlank.SelectObject(OldPen);
}

BOOL CMapView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default	
	return CScrollView::OnSetCursor(pWnd, nHitTest, message);	
}

void CMapView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_MouseXY = point;

	CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
	CString strText;
	strText.Format("X:%d / Y:%d", point.x, point.y);
	pFrame->m_wndStatusBar.SetPaneText(1, strText);

	CScrollView::OnMouseMove(nFlags, point);
}

void CMapView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_flag_LButton = 1;
	CScrollView::OnLButtonDown(nFlags, point);
}

void CMapView::OnLButtonUp(UINT nFlags, CPoint point) 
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
	if(GetDocument()->m_ObjHeadList.GetCount() >= OBJ_MAX && m_flag_LButton ==1 && GetDocument()->m_ChkAddObj==1)
	{
		MessageBox("더 이상 오브젝트를 추가할 수 없습니다.","알림",MB_OK);
	}
	else if(GetDocument()->m_Tile_BMP && m_flag_LButton ==1 && GetDocument()->m_ChkAddObj==1)
	{
		ObjHead *p	= new ObjHead;	
		//p->x		= point.x+GetScrollPos(SB_HORZ);
		//p->y		= point.y+GetScrollPos(SB_VERT);
		
		POSITION Findpos = GetDocument()->m_ObjList.FindIndex(ControlView->m_CtrListObj.GetCurSel());
		ObjNode* ObjListNode = (ObjNode*)GetDocument()->m_ObjList.GetAt(Findpos);		
		p->Type		= ObjListNode->Type;
		p->SorRt	= ObjListNode->SorRt;
		p->x		= point.x-(ObjListNode->SorRt.Width()>>1)+GetScrollPos(SB_HORZ);
		p->y		= point.y-ObjListNode->SorRt.Height()+GetScrollPos(SB_VERT);

		GetDocument()->m_ObjHeadList.AddTail((void*)p);

		m_flag_LButton=0;
		Invalidate(0);
	}
	CScrollView::OnLButtonUp(nFlags, point);
}

void CMapView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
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

	switch(nFlags) {
	/*case 71:	//북서쪽
		GetDocument()->m_MapCouserX+=(GetDocument()->m_MapCouserY&1)-1;
		GetDocument()->m_MapCouserY--;
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;
		break;
	case 72:	//북쪽		
		if(GetDocument()->m_MapCouserY > 0)
			GetDocument()->m_MapCouserY-=2;
		if(GetDocument()->m_MapCouserY < 0)	GetDocument()->m_MapCouserY=0;
		break;
	case 73:	//북동쪽		
		GetDocument()->m_MapCouserX+=(GetDocument()->m_MapCouserY&1);
		GetDocument()->m_MapCouserY--;		
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		if(GetDocument()->m_MapCouserX > GetDocument()->m_MapSizeX-1) GetDocument()->m_MapCouserX = GetDocument()->m_MapSizeX-1;		
		break;
	case 75:	//서쪽
		if(GetDocument()->m_MapCouserX > 0)
			GetDocument()->m_MapCouserX--;
		break;
	case 77:	//동쪽		
		if(GetDocument()->m_MapCouserX < (GetDocument()->m_MapSizeX-1))
			GetDocument()->m_MapCouserX++;			
		break;
	case 79:	//남서쪽
		GetDocument()->m_MapCouserX+=(GetDocument()->m_MapCouserY&1)-1;
		GetDocument()->m_MapCouserY++;
		if(GetDocument()->m_MapCouserY > GetDocument()->m_MapSizeY-1) GetDocument()->m_MapCouserY = GetDocument()->m_MapSizeY-1;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;		
		break;
	case 80:	//남쪽		
		if(GetDocument()->m_MapCouserY < (GetDocument()->m_MapSizeY-2))
			GetDocument()->m_MapCouserY+=2;
		break;
	case 81:	//남동쪽
		GetDocument()->m_MapCouserX+=(GetDocument()->m_MapCouserY&1);
		GetDocument()->m_MapCouserY++;		
		if(GetDocument()->m_MapCouserY > GetDocument()->m_MapSizeY-1) GetDocument()->m_MapCouserY = GetDocument()->m_MapSizeY-1;
		if(GetDocument()->m_MapCouserX > GetDocument()->m_MapSizeX-1) GetDocument()->m_MapCouserX = GetDocument()->m_MapSizeX-1;
		break;
		*/
	case 71:	//북서쪽
		GetDocument()->m_MapCouserX--;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;
		break;
	case 72:	//북쪽		
		GetDocument()->m_MapCouserY--;
		GetDocument()->m_MapCouserX--;
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;
		break;
	case 73:	//북동쪽
		GetDocument()->m_MapCouserY--;
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		break;
	case 75:	//서쪽
		GetDocument()->m_MapCouserY++;
		GetDocument()->m_MapCouserX--;
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;
		break;
	case 77:	//동쪽
		GetDocument()->m_MapCouserY--;
		GetDocument()->m_MapCouserX++;
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;
		break;
	case 79:	//남서쪽
		GetDocument()->m_MapCouserY++;
		if(GetDocument()->m_MapCouserY > GetDocument()->m_MapSizeY-1) GetDocument()->m_MapCouserY = GetDocument()->m_MapSizeY-1;
		break;
	case 80:	//남쪽
		GetDocument()->m_MapCouserY++;
		GetDocument()->m_MapCouserX++;
		if(GetDocument()->m_MapCouserY < 0) GetDocument()->m_MapCouserY = 0;
		if(GetDocument()->m_MapCouserX < 0) GetDocument()->m_MapCouserX = 0;
		break;
	case 81:	//남동쪽
		GetDocument()->m_MapCouserX++;
		if(GetDocument()->m_MapCouserX > GetDocument()->m_MapSizeX-1) GetDocument()->m_MapCouserX = GetDocument()->m_MapSizeX-1;
		break;
	case 28:	//Enter
		GetDocument()->m_MapArr[GetDocument()->m_MapCouserY][GetDocument()->m_MapCouserX] = TileView->m_Sel_Tile;
		break;
	}

	ControlView->m_MoveCouser = (GetDocument()->m_MapCouserY*GetDocument()->m_MapSizeX)+GetDocument()->m_MapCouserX;
	ControlView->UpdateData(0);
	Invalidate(0);
	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMapView::OnRButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	POSITION pos1, pos2;
	//RECT* rt2;
	RECT temp;

	for( pos1 = GetDocument()->m_ObjHeadList.GetHeadPosition(); ( pos2 = pos1 ) != NULL; )
	{
		ObjHead* ObjH = (ObjHead*)(GetDocument()->m_ObjHeadList.GetNext( pos1 ));				
		temp.left	= ObjH->x - GetScrollPos(SB_HORZ);
		temp.top	= ObjH->y - GetScrollPos(SB_VERT);
		temp.right	= ObjH->x + ObjH->SorRt.Width() -GetScrollPos(SB_HORZ);
		temp.bottom	= ObjH->y + ObjH->SorRt.Height() -GetScrollPos(SB_VERT);
		if( (temp.left < point.x) && (temp.right > point.x) && (temp.top < point.y) && (temp.bottom > point.y) )
		{
			delete ObjH;
			GetDocument()->m_ObjHeadList.RemoveAt( pos2 );
			break;
		}
	}

	Invalidate(0);

	CScrollView::OnRButtonUp(nFlags, point);
}
