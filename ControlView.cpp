// ControlView.cpp : implementation file
//

#include "stdafx.h"
#include "IsoMapTool.h"
#include "ObjNameDlg.h"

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
// CControlView

IMPLEMENT_DYNCREATE(CControlView, CFormView)

CControlView::CControlView()
	: CFormView(CControlView::IDD)
{
	//{{AFX_DATA_INIT(CControlView)
	m_MapSizex_Temp = 50;
	m_MapSizey_Temp = 50;
	m_TileSizex_Temp = 64;
	m_TileSizey_Temp = 32;
	m_MapGuideView_Temp = 1;
	m_TileGuideView_Temp = 1;
	m_TileIndexView = FALSE;
	m_MapIndexView = FALSE;
	m_MoveCouser = 0;
	m_FillTile_Start = 0;
	m_FillTile_End = 0;
	m_Map_Attribute = 0;
	m_ChkAddObj_Temp = FALSE;
	m_ShowObjTemp = 1;
	m_MLine = FALSE;
	//}}AFX_DATA_INIT
}

CControlView::~CControlView()
{
}

void CControlView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CControlView)
	DDX_Control(pDX, IDC_LIST_OBJ, m_CtrListObj);
	DDX_Control(pDX, IDC_EDIT_COLORKEY, m_CtrColorKey);
	DDX_Text(pDX, IDC_EDIT_MAPSIZE_X, m_MapSizex_Temp);
	DDV_MinMaxInt(pDX, m_MapSizex_Temp, 0, 1000);
	DDX_Text(pDX, IDC_EDIT_MAPSIZE_Y, m_MapSizey_Temp);
	DDV_MinMaxInt(pDX, m_MapSizey_Temp, 0, 1000);
	DDX_Text(pDX, IDC_EDIT_TILESIZE_X, m_TileSizex_Temp);
	DDV_MinMaxInt(pDX, m_TileSizex_Temp, 0, 1000);
	DDX_Text(pDX, IDC_EDIT_TILESIZE_Y, m_TileSizey_Temp);
	DDV_MinMaxInt(pDX, m_TileSizey_Temp, 0, 1000);
	DDX_Check(pDX, IDC_CHK_MAP_GUIDE, m_MapGuideView_Temp);
	DDX_Check(pDX, IDC_CHK_TILE_GUIDE, m_TileGuideView_Temp);
	DDX_Check(pDX, IDC_CHK_TILE_INDEX_VIEW, m_TileIndexView);
	DDX_Check(pDX, IDC_CHK_MAP_INDEX_VIEW, m_MapIndexView);
	DDX_Text(pDX, IDC_EDIT_MOVE_COUSER, m_MoveCouser);
	DDV_MinMaxInt(pDX, m_MoveCouser, 0, 30000);
	DDX_Text(pDX, IDC_EDIT_FILL_TILE_START, m_FillTile_Start);
	DDV_MinMaxInt(pDX, m_FillTile_Start, 0, 30000);
	DDX_Text(pDX, IDC_EDIT_FILL_TILE_END, m_FillTile_End);
	DDV_MinMaxInt(pDX, m_FillTile_End, 0, 30000);
	DDX_Text(pDX, IDC_EDIT_ATTRIBUTE, m_Map_Attribute);
	DDV_MinMaxInt(pDX, m_Map_Attribute, 0, 1000);
	DDX_Check(pDX, IDC_CHK_ADD_OBJ, m_ChkAddObj_Temp);
	DDX_Check(pDX, IDC_CHK_SHOW_OBJ, m_ShowObjTemp);
	DDX_Check(pDX, IDC_CHK_MLINE, m_MLine);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CControlView, CFormView)
	//{{AFX_MSG_MAP(CControlView)
	ON_EN_CHANGE(IDC_EDIT_MAPSIZE_X, OnChangeEditMapsizeX)
	ON_EN_CHANGE(IDC_EDIT_MAPSIZE_Y, OnChangeEditMapsizeY)
	ON_EN_CHANGE(IDC_EDIT_TILESIZE_X, OnChangeEditTilesizeX)
	ON_EN_CHANGE(IDC_EDIT_TILESIZE_Y, OnChangeEditTilesizeY)
	ON_BN_CLICKED(IDC_CHK_TILE_GUIDE, OnChkTileGuide)
	ON_BN_CLICKED(IDC_CHK_MAP_GUIDE, OnChkMapGuide)
	ON_BN_CLICKED(IDC_CHK_TILE_INDEX_VIEW, OnChkTileIndexView)
	ON_BN_CLICKED(IDC_CHK_MAP_INDEX_VIEW, OnChkMapIndexView)
	ON_EN_CHANGE(IDC_EDIT_MOVE_COUSER, OnChangeEditMoveCouser)
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_BUTTON_FILL_OK, OnButtonFillOk)
	ON_BN_CLICKED(IDC_RADIO_COLORKEY, OnRadioColorkey)
	ON_BN_CLICKED(IDC_RADIO_MANUAL, OnRadioManual)
	ON_BN_CLICKED(IDC_RADIO_AP, OnRadioAp)
	ON_BN_CLICKED(IDC_RADIO_AR, OnRadioAr)
	ON_BN_CLICKED(IDC_ADD_OBJ, OnAddObj)
	ON_LBN_DBLCLK(IDC_LIST_OBJ, OnDblclkListObj)
	ON_BN_CLICKED(IDC_DEL_OBJ, OnDelObj)
	ON_BN_CLICKED(IDC_CHK_ADD_OBJ, OnChkAddObj)
	ON_BN_CLICKED(IDC_CHK_SHOW_OBJ, OnChkShowObj)
	ON_COMMAND(IDM_EXPORT_MAP, OnExportMap)
	ON_BN_CLICKED(IDC_CHK_MLINE, OnChkMline)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CControlView diagnostics

#ifdef _DEBUG
void CControlView::AssertValid() const
{
	CFormView::AssertValid();
}

void CControlView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CControlView message handlers

void CControlView::OnChangeEditMapsizeX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CFormView::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_MapSizeX = m_MapSizex_Temp;

	CSize sizeTotal;
	SIZE Page ;
	SIZE Line ;

	int fl_editx = (GetDocument()->m_TileSizeX>>1)*(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY)*-1;
	int fl_edity = (GetDocument()->m_TileSizeY>>1)*abs(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY);

	sizeTotal.cx = GetDocument()->m_MapSizeX*GetDocument()->m_TileSizeX+fl_editx;
	sizeTotal.cy = GetDocument()->m_MapSizeY*GetDocument()->m_TileSizeY+fl_edity;
			
	Page.cx = 1;
	Page.cy = 1;
		
	Line.cx = 50;
	Line.cy = 50;

	MapView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);

	MapView->Invalidate(1);
}

void CControlView::OnChangeEditMapsizeY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CFormView::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_MapSizeY = m_MapSizey_Temp;

	CSize sizeTotal;
	SIZE Page ;
	SIZE Line ;

	int fl_editx = (GetDocument()->m_TileSizeX>>1)*(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY)*-1;
	int fl_edity = (GetDocument()->m_TileSizeY>>1)*abs(GetDocument()->m_MapSizeX - GetDocument()->m_MapSizeY);

	sizeTotal.cx = GetDocument()->m_MapSizeX*GetDocument()->m_TileSizeX+fl_editx;
	sizeTotal.cy = GetDocument()->m_MapSizeY*GetDocument()->m_TileSizeY+fl_edity;
				
	Page.cx = 1;
	Page.cy = 1;
		
	Line.cx = 50;
	Line.cy = 50;

	MapView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);

	MapView->Invalidate(1);
}

void CControlView::OnChangeEditTilesizeX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CFormView::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_TileSizeX = m_TileSizex_Temp;

	CSize sizeTotal;
	SIZE Page ;
	SIZE Line ;

	sizeTotal.cx = GetDocument()->m_MapSizeX*GetDocument()->m_TileSizeX;
	sizeTotal.cy = GetDocument()->m_MapSizeY*GetDocument()->m_TileSizeY;
			
	Page.cx = 1;
	Page.cy = 1;
		
	Line.cx = 50;
	Line.cy = 50;

	MapView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);

	TileView->Invalidate(1);
	MapView->Invalidate(1);	
}

void CControlView::OnChangeEditTilesizeY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CFormView::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_TileSizeY = m_TileSizey_Temp;

	CSize sizeTotal;
	SIZE Page ;
	SIZE Line ;

	sizeTotal.cx = GetDocument()->m_MapSizeX*GetDocument()->m_TileSizeX;
	sizeTotal.cy = GetDocument()->m_MapSizeY*GetDocument()->m_TileSizeY;
			
	Page.cx = 1;
	Page.cy = 1;
		
	Line.cx = 50;
	Line.cy = 50;

	MapView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);

	TileView->Invalidate(1);
	MapView->Invalidate(1);	
}

void CControlView::OnChkTileGuide() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_TileGuideView = m_TileGuideView_Temp;	
	TileView->Invalidate();
}

void CControlView::OnChkMapGuide() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_MapGuideView = m_MapGuideView_Temp;	
	MapView->Invalidate();
}

void CControlView::OnChkTileIndexView() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_TIndexView = m_TileIndexView;
	TileView->Invalidate();
}

void CControlView::OnChkMapIndexView() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_MIndexView = m_MapIndexView;
	MapView->Invalidate();	
}

void CControlView::OnChkAddObj() 
{
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_ChkAddObj = m_ChkAddObj_Temp;
}


void CControlView::OnChkShowObj() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_ShowObj = m_ShowObjTemp;
	MapView->Invalidate();
}

void CControlView::OnChangeEditMoveCouser() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CFormView::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_MapCouserX = m_MoveCouser%GetDocument()->m_MapSizeX;
	GetDocument()->m_MapCouserY = m_MoveCouser/GetDocument()->m_MapSizeX;
	MapView->Invalidate();
}

void CControlView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CFormView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CControlView::OnButtonFillOk() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	for(int i=m_FillTile_Start; i<(m_FillTile_End+1); i++)
	{
		GetDocument()->m_MapArr[i/GetDocument()->m_MapSizeY][i%GetDocument()->m_MapSizeX] = m_Map_Attribute;
	}
	MapView->Invalidate();
}

void CControlView::OnRadioColorkey() 
{
	// TODO: Add your control notification handler code here
	GetDocument()->m_Radio_Flag = 0;
}

void CControlView::OnRadioManual() 
{
	// TODO: Add your control notification handler code here
	GetDocument()->m_Radio_Flag = 1;
}

void CControlView::OnRadioAp() 
{
	// TODO: Add your control notification handler code here
	GetDocument()->m_Radio_Flag = 2;
}

void CControlView::OnRadioAr() 
{
	// TODO: Add your control notification handler code here
	GetDocument()->m_Radio_Flag = 3;
}

void CControlView::OnAddObj() 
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
	// TODO: Add your control notification handler code here
	ObjNode *p	= new ObjNode;	
	p->SorRt	= ObjView->m_rt;
	p->str		= "\0";
	p->Type		= 0;
	GetDocument()->m_ObjList.AddTail((void*)p);
	
	CObjNameDlg DlgName;

	if(DlgName.DoModal()==IDOK)
	{
		if(DlgName.m_EditName.GetLength()==0)
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			//p->Name.Format("%d_Action", m_CtrListAction.GetCount());
			p->str.Format("%d:%d%d%d%d%d_Action", p->Type, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds );
		}
		else
		{
			//p->str = DlgName.m_EditName;
			p->Type = DlgName.m_EditType;
			p->str.Format("%d:%s", p->Type, DlgName.m_EditName);
		}	
		
		//리스트박스에 파일명 추가
		m_CtrListObj.ResetContent();
		pos = GetDocument()->m_ObjList.GetHeadPosition();
		while(pos)
		{
			ObjNode* node = (ObjNode*)GetDocument()->m_ObjList.GetNext(pos);
			m_CtrListObj.AddString(node->str);
		}
		//if(GetDocument()->m_ObjList.GetCount()>0)
	}	
}

void CControlView::OnDelObj() 
{
	// TODO: Add your control notification handler code here
	if(GetDocument()->m_ObjList.GetCount()==0)
	{
		MessageBox("더 이상 삭제할 오브젝트가 없습니다.","알림",MB_OK);
	}
	else
	{
		POSITION Findpos = GetDocument()->m_ObjList.FindIndex(m_CtrListObj.GetCurSel());
		ObjNode* ObjListNode = (ObjNode*)GetDocument()->m_ObjList.GetAt(Findpos);

		delete ObjListNode;
		GetDocument()->m_ObjList.RemoveAt( Findpos );

		m_CtrListObj.ResetContent();
		POSITION pos = GetDocument()->m_ObjList.GetHeadPosition();
		while(pos)
		{		
			ObjNode* ListNode = (ObjNode*)GetDocument()->m_ObjList.GetNext(pos);
			m_CtrListObj.AddString(ListNode->str.GetBuffer(ListNode->str.GetLength()));
		}
	}
}

void CControlView::OnDblclkListObj() 
{
	// TODO: Add your control notification handler code here
	int sel = m_CtrListObj.GetCurSel();
	CObjNameDlg aname;
	if(aname.DoModal()==IDOK)
	{
		POSITION Findpos = GetDocument()->m_ObjList.FindIndex(sel);	
		ObjNode* ObjListNode = (ObjNode*)GetDocument()->m_ObjList.GetAt(Findpos);
				
		ObjListNode->Type = aname.m_EditType;
		ObjListNode->str.Format("%d:%s", ObjListNode->Type, aname.m_EditName);
		
		m_CtrListObj.ResetContent();
		POSITION pos = GetDocument()->m_ObjList.GetHeadPosition();
		while(pos)
		{
			ObjNode* ACtionList = (ObjNode*)GetDocument()->m_ObjList.GetNext(pos);
			m_CtrListObj.AddString(ACtionList->str.GetBuffer(ACtionList->str.GetLength()));		
		}
	}
}


void CControlView::OnExportMap() 
{
	// TODO: Add your command handler code here
	
}

void CControlView::OnChkMline() 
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
	// TODO: Add your control notification handler code here
	UpdateData(1);
	GetDocument()->m_MLine = m_MLine;
	MapView->Invalidate();	
}
