// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "IsoMapTool.h"

#include "MainFrm.h"

#include "IsoMapToolDoc.h"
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
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	
}

CMainFrame::~CMainFrame()
{
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	this->DragAcceptFiles(1);	//드래그&드롭을 가능하게 해주는 함수.
	
	//if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
	//	return -1;
	//View 추가를 위해서 리턴값을 수정한다.
	if (CFrameWnd::OnCreate(lpCreateStruct) == TRUE)
		return TRUE;
	
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndStatusBar.SetPaneInfo(1,ID_SEPARATOR,SBPS_NORMAL,150);
	m_wndStatusBar.SetPaneInfo(2,ID_SEPARATOR,SBPS_NORMAL,150);
	m_wndStatusBar.SetPaneInfo(3,ID_SEPARATOR,SBPS_NORMAL,200);
	//m_wndStatusBar.SetPaneInfo(4,ID_SEPARATOR,SBPS_NORMAL,150);
	
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers


BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	/*if(m_WndSplitter1.CreateStatic(this,2,1))
	{		
		m_WndSplitter1.CreateView(1,0,RUNTIME_CLASS(CControlView),CSize(0,0),pContext);
	}

	if(m_WndSplitter2.CreateStatic(&m_WndSplitter1, 1, 2,WS_CHILD|WS_VISIBLE))
	{
		m_WndSplitter2.CreateView(0,0,RUNTIME_CLASS(CTileView),CSize(0,0),pContext);	
		m_WndSplitter2.CreateView(0,1,RUNTIME_CLASS(CIsoMapToolView),CSize(0,0),pContext);	
	}
	
	m_WndSplitter1.SetRowInfo(0,600,10);
	m_WndSplitter2.SetColumnInfo(0,300,10);*/
	
	if(m_WndSplitter1.CreateStatic(this,2,1))
	{		
		m_WndSplitter1.CreateView(1,0,RUNTIME_CLASS(CControlView),CSize(0,0),pContext);
	}
	if(m_WndSplitter2.CreateStatic(&m_WndSplitter1, 1, 2,WS_CHILD|WS_VISIBLE))
	{
		m_WndSplitter2.CreateView(0,1,RUNTIME_CLASS(CMapView),CSize(0,0),pContext);
	}

	if(m_WndSplitter3.CreateStatic(&m_WndSplitter2, 2, 1,WS_CHILD|WS_VISIBLE))
	{
		m_WndSplitter3.CreateView(0,0,RUNTIME_CLASS(CTileView),CSize(0,0),pContext);		
		m_WndSplitter3.CreateView(1,0,RUNTIME_CLASS(CObjView),CSize(0,0),pContext);	
	}
	
	m_WndSplitter1.SetRowInfo(0,600,10);
	m_WndSplitter2.SetColumnInfo(0,300,10);
	m_WndSplitter3.SetRowInfo(0,300,10);
	
	return 1;

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}
