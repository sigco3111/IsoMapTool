// IsoMapToolDoc.cpp : implementation of the CIsoMapToolDoc class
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
// CIsoMapToolDoc

IMPLEMENT_DYNCREATE(CIsoMapToolDoc, CDocument)

BEGIN_MESSAGE_MAP(CIsoMapToolDoc, CDocument)
	//{{AFX_MSG_MAP(CIsoMapToolDoc)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_COMMAND(ID_ADD_TILE, OnAddTile)
	ON_COMMAND(ID_ADD_OBJ, OnAddObj)
	ON_COMMAND(IDM_EXPORT_MAP, OnExportMap)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIsoMapToolDoc construction/destruction

CIsoMapToolDoc::CIsoMapToolDoc()
{
	// TODO: add one-time construction code here
	m_TileLoad	= 0;
	m_ObjLoad	= 0;

	m_TileSizeX	= 64;
	m_TileSizeY	= 32;
	m_MapSizeX	= 50;
	m_MapSizeY	= 50;
	m_MapCouserX	= 0;
	m_MapCouserY	= 0;

	m_TileGuideView = 1;
	m_MapGuideView = 1;
	m_TIndexView = 0;
	m_MIndexView = 0;

	m_ChkAddObj = 0;
	m_ShowObj = 1;

	m_Radio_Flag = 0;
	m_SelObj = 0;

	m_Tile_FileName = "0";
	m_Obj_FileName = "0";

	m_R = 32;
	m_G = 144;
	m_B = 32;

	m_Obj_R = 0;
	m_Obj_G = 0;
	m_Obj_B = 0;

	memset(m_MapArr, 0, MapArrMax_X*MapArrMax_Y);

	m_MLine = 0;
}

CIsoMapToolDoc::~CIsoMapToolDoc()
{
}

BOOL CIsoMapToolDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CIsoMapToolDoc serialization

void CIsoMapToolDoc::Serialize(CArchive& ar)
{
	//////////////////////////////////////////////////////// CView 객체 받아 오기......
	CMapView*		MapView;
	CTileView*		TileView;
	CObjView*		ObjView;
	CControlView*	ControlView;
	POSITION pos = GetFirstViewPosition();
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CMapView)))
		{
			MapView = (CMapView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CTileView)))
		{
			TileView = (CTileView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CObjView)))
		{
			ObjView = (CObjView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CControlView)))
		{
			ControlView = (CControlView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	if (ar.IsStoring())
	{
		// TODO: add storing code here (저장하기)
		if(m_Tile_FileName != "0")
		{
			ar << m_Tile_FileName;
			ar << m_Obj_FileName;
			ar << m_Obj_R;
			ar << m_Obj_G;
			ar << m_Obj_B;
			ar << m_MapSizeX;
			ar << m_MapSizeY;
			ar << m_TileSizeX;
			ar << m_TileSizeY;

			for(int j=0; j<m_MapSizeY; j++)
				for(int i=0; i<m_MapSizeX; i++)
				{
					ar << m_MapArr[j][i];
				}
			
			WORD	temp = m_ObjList.GetCount();
			ar << temp;

			POSITION pos = m_ObjList.GetHeadPosition();
			while(pos)
			{
				ObjNode* node = (ObjNode*)m_ObjList.GetNext(pos);				
				ar << node->SorRt;
				ar << node->str;
				ar << node->Type;
			}

			temp = m_ObjHeadList.GetCount();
			ar << temp;

			pos = m_ObjHeadList.GetHeadPosition();
			while(pos)
			{
				ObjHead* node2 = (ObjHead*)m_ObjHeadList.GetNext(pos);				
				ar << node2->SorRt;
				ar << node2->Type;
				ar << node2->x;
				ar << node2->y;
			}
		}
		else
		{
			//저장 않해!
		}
	}
	else
	{
		// TODO: add loading code here	(불러오기)
		ar >> m_Tile_FileName;
		ar >> m_Obj_FileName;
		ar >> m_Obj_R;
		ar >> m_Obj_G;
		ar >> m_Obj_B;
		ar >> m_MapSizeX;
		ar >> m_MapSizeY;
		ar >> m_TileSizeX;
		ar >> m_TileSizeY;
		
		ControlView->m_MapSizex_Temp = m_MapSizeX;
		ControlView->m_MapSizey_Temp = m_MapSizeY;
		ControlView->m_TileSizex_Temp = m_TileSizeX;
		ControlView->m_TileSizey_Temp = m_TileSizeY;

		for(int j=0; j<m_MapSizeY; j++)
			for(int i=0; i<m_MapSizeX; i++)
			{
				ar >> m_MapArr[j][i];
			}

		WORD MaxObj;
		ar >> MaxObj;
		
		for(int i=0; i<MaxObj; i++)
		{
			ObjNode *p	= new ObjNode;
			ar >> p->SorRt;
			ar >> p->str;
			ar >> p->Type;
			m_ObjList.AddTail((void*)p);
			ControlView->m_CtrListObj.AddString(p->str);
		}

		ar >> MaxObj;
		for(i=0; i<MaxObj; i++)
		{
			ObjHead* node2 = new ObjHead;
			ar >> node2->SorRt;
			ar >> node2->Type;
			ar >> node2->x;
			ar >> node2->y;
			m_ObjHeadList.AddTail((void*)node2);
		}

		if(m_TileLoad)
		{
			m_Tile_BMP.ReleaseImgDCObjectMakedFromFile();
		}
		if(m_ObjLoad)
		{
			m_Obj_BMP.ReleaseImgDCObjectMakedFromFile();			
		}
		//BMP 경로 && DC 추가
		CDC* pDC = TileView->GetDC();
		CDC* pDC2 = ObjView->GetDC();

		if(m_Tile_FileName != "0")
		{			
			m_Tile_BMP.LoadBmpFromFile(pDC, m_Tile_FileName);
			m_TileLoad = 1;
		}		

		if(m_Obj_FileName != "0")
		{			
			m_Obj_BMP.LoadBmpFromFile(pDC2, m_Obj_FileName);
			m_ObjLoad = 1;
		}
				
		CSize sizeTotal;
		SIZE Page ;
		SIZE Line ;

		sizeTotal.cx = m_Tile_BMP.GetWidth();
		sizeTotal.cy = m_Tile_BMP.GetHeight();
			
		Page.cx = 1;
		Page.cy = 1;
		
		Line.cx = 50;
		Line.cy = 50;

		TileView->ReleaseDC(pDC);
		TileView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);

		sizeTotal.cx = m_Obj_BMP.GetWidth();
		sizeTotal.cy = m_Obj_BMP.GetHeight();
		
		ObjView->ReleaseDC(pDC2);
		ObjView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);
		
		TileView->Invalidate(1);
		ObjView->Invalidate(1);
		MapView->Invalidate(1);
		ControlView->UpdateData(0);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CIsoMapToolDoc diagnostics

#ifdef _DEBUG
void CIsoMapToolDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CIsoMapToolDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CIsoMapToolDoc commands

void CIsoMapToolDoc::OnFileNew() 
{
	// TODO: Add your command handler code here
	/*static char BASED_CODE szFilter[] = "BMP Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	CFileDialog BmpDlg (TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter,NULL);
	static char BASED_CODE szFilter2[] = "MAP Files (*.map)|*.SPR|All Files (*.*)|*.*||";
	CFileDialog MapDlg (TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter2,NULL);

	int messageflag;
	if(IsModified())
	{
		messageflag=MessageBox(0,"변경내용을 저장할까요?","변경",MB_YESNOCANCEL);
		if(messageflag==IDYES)
		{
			if(MapDlg.DoModal()==IDOK)
			{
				OnSaveDocument(MapDlg.GetPathName());
			}
		}
		else if(messageflag==IDNO)
		{
		}
		else if(messageflag==IDCANCEL)
		{
		}
	}
	else
	{
	}*/
}

void CIsoMapToolDoc::OnAddTile()
{
	//////////////////////////////////////////////////////// CView 객체 받아 오기......
	CMapView*		MapView;
	CTileView*		TileView;
	CObjView*		ObjView;
	CControlView*	ControlView;
	POSITION pos = GetFirstViewPosition();
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CMapView)))
		{
			MapView = (CMapView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CTileView)))
		{
			TileView = (CTileView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CObjView)))
		{
			ObjView = (CObjView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CControlView)))
		{
			ControlView = (CControlView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	// TODO: Add your command handler code here
	static char BASED_CODE szFilter[] = "타일 : BMP Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	CFileDialog BMPOpenDlg(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter,NULL);
	if(BMPOpenDlg.DoModal()==IDOK)
	{
		if(m_TileLoad)
		{
			m_Tile_BMP.ReleaseImgDCObjectMakedFromFile();
		}
		//BMP 경로 && DC 추가
		CDC* pDC = TileView->GetDC();		
		m_Tile_BMP.LoadBmpFromFile(pDC, BMPOpenDlg.GetFileName());
		m_Tile_FileName = BMPOpenDlg.GetFileName();
		
		CSize sizeTotal;
		SIZE Page ;
		SIZE Line ;

		sizeTotal.cx = m_Tile_BMP.GetWidth();
		sizeTotal.cy = m_Tile_BMP.GetHeight();
			
		Page.cx = 1;
		Page.cy = 1;
		
		Line.cx = 50;
		Line.cy = 50;

		TileView->ReleaseDC(pDC);
		TileView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);
		
		TileView->Invalidate(1);
		MapView->Invalidate(1);
		
		m_TileLoad = 1;
	}
}

void CIsoMapToolDoc::OnAddObj() 
{
	// TODO: Add your command handler code here
	//////////////////////////////////////////////////////// CView 객체 받아 오기......
	CMapView*		MapView;
	CTileView*		TileView;
	CObjView*		ObjView;
	CControlView*	ControlView;
	POSITION pos = GetFirstViewPosition();
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CMapView)))
		{
			MapView = (CMapView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CTileView)))
		{
			TileView = (CTileView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CObjView)))
		{
			ObjView = (CObjView*)p;				
		}
	}
	pos = GetFirstViewPosition();	
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CControlView)))
		{
			ControlView = (CControlView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	// TODO: Add your command handler code here
	static char BASED_CODE szFilter[] = "오브젝트 : BMP Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	CFileDialog BMPOpenDlg(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter,NULL);
	if(BMPOpenDlg.DoModal()==IDOK)
	{
		if(m_ObjLoad)
		{
			m_Obj_BMP.ReleaseImgDCObjectMakedFromFile();
		}
		//BMP 경로 && DC 추가		
		CDC* pDC = ObjView->GetDC();		
		m_Obj_BMP.LoadBmpFromFile(pDC, BMPOpenDlg.GetFileName());
		m_Obj_FileName = BMPOpenDlg.GetFileName();
		
		CSize sizeTotal;
		SIZE Page ;
		SIZE Line ;

		sizeTotal.cx = m_Obj_BMP.GetWidth();
		sizeTotal.cy = m_Obj_BMP.GetHeight();
			
		Page.cx = 1;
		Page.cy = 1;
		
		Line.cx = 50;
		Line.cy = 50;

		ObjView->ReleaseDC(pDC);
		ObjView->SetScrollSizes(MM_TEXT, sizeTotal,Page,Line);
		
		ObjView->Invalidate(1);
		MapView->Invalidate(1);
		m_ObjLoad = 1;
	}
}


void CIsoMapToolDoc::OnExportMap() 
{
	// TODO: Add your command handler code here
	static char BASED_CODE szFilter[] = "MAP Files (*.MAP)|*.bmp|All Files (*.*)|*.*||";
	CFileDialog fdlg (TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter,NULL);

	#define MAX_EXPORT_TEMP 50

	int i, j;
	FILE *fp=NULL;
	char buff[MAX_EXPORT_TEMP];
	if(fdlg.DoModal()==IDOK)
	{
		fp = fopen(fdlg.GetFileTitle(), "wt");		

		///////////////////////////////////////////////////////////		TileMap의 배열
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "const image TileMap[%d]={", m_MapSizeX);
		fwrite(buff, 30, 1, fp);

		for(i=0;i<m_MapSizeX;i++)
		{
			ZeroMemory(buff, MAX_EXPORT_TEMP);
			sprintf(buff, "%c", 10);
			fwrite(buff, 5, 1, fp);

			ZeroMemory(buff, MAX_EXPORT_TEMP);
			sprintf(buff, "{");
			fwrite(buff, 5, 1, fp);

			for(j=0;j<m_MapSizeY;j++)
			{
				ZeroMemory(buff, MAX_EXPORT_TEMP);
				sprintf(buff, "%d,", m_MapArr[j][i]);
				fwrite(buff, 5, 1, fp);
			}

			ZeroMemory(buff, MAX_EXPORT_TEMP);
			sprintf(buff, "},");
			fwrite(buff, 5, 1, fp);
		}

		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "};%c%c",10,10);
		fwrite(buff, 5, 1, fp);

		///////////////////////////////////////////////////////////		TileObject Sort		
		ObjHead *Temp_Obj = new ObjHead[m_ObjHeadList.GetCount()];
		ZeroMemory(Temp_Obj, sizeof(ObjHead)*m_ObjHeadList.GetCount());
		
		i=0;
		POSITION pos = m_ObjHeadList.GetHeadPosition();
		while(pos)
		{
			ObjHead* ListNode = (ObjHead*)m_ObjHeadList.GetNext(pos);
			Temp_Obj[i] = *ListNode;
			i++;
		}

		ObjHead t;
		for(i=0; i<m_ObjHeadList.GetCount()-1; i++)
			for(int j=i+1 ; j<m_ObjHeadList.GetCount(); j++)
				if(Temp_Obj[i].y > Temp_Obj[j].y)
				{
					t=Temp_Obj[i];				
					Temp_Obj[i] = Temp_Obj[j];
					Temp_Obj[j] = t;
				}

		///////////////////////////////////////////////////////////		TileObject의 X좌표
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "int TileObj_X[%d]={", m_ObjHeadList.GetCount());
		fwrite(buff, 30, 1, fp);

		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "%c", 10);
		fwrite(buff, 5, 1, fp);

		for(i=0; i<m_ObjHeadList.GetCount(); i++)
		{
			ZeroMemory(buff, MAX_EXPORT_TEMP);
			sprintf(buff, "%d,", Temp_Obj[i].x+(m_TileSizeX>>1));
			//sprintf(buff, "%d,", Temp_Obj[i].x);
			fwrite(buff, 5, 1, fp);

			if(i%10 == 0)
			{
				ZeroMemory(buff, MAX_EXPORT_TEMP);
				sprintf(buff, "%c", 10);
				fwrite(buff, 5, 1, fp);
			}
		}
		
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "};%c%c",10,10);
		fwrite(buff, 5, 1, fp);

		///////////////////////////////////////////////////////////		TileObject의 Y좌표
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "int TileObj_Y[%d]={", m_ObjHeadList.GetCount());
		fwrite(buff, 30, 1, fp);

		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "%c", 10);
		fwrite(buff, 5, 1, fp);

		for(i=0; i<m_ObjHeadList.GetCount(); i++)
		{
			ZeroMemory(buff, MAX_EXPORT_TEMP);
			//sprintf(buff, "%d,", Temp_Obj[i].y+(m_TileSizeY>>1));
			sprintf(buff, "%d,", Temp_Obj[i].y);
			fwrite(buff, 5, 1, fp);

			if(i%10 == 0)
			{
				ZeroMemory(buff, MAX_EXPORT_TEMP);
				sprintf(buff, "%c", 10);
				fwrite(buff, 5, 1, fp);
			}
		}
		
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "};%c%c",10,10);
		fwrite(buff, 5, 1, fp);

		///////////////////////////////////////////////////////////		TileObject의 타입
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "const image TileObj_Type={");
		fwrite(buff, 30, 1, fp);

		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "%c", 10);
		fwrite(buff, 5, 1, fp);

		for(i=0; i<m_ObjHeadList.GetCount(); i++)
		{
			ZeroMemory(buff, MAX_EXPORT_TEMP);
			sprintf(buff, "%d,", Temp_Obj[i].Type);
			fwrite(buff, 5, 1, fp);

			if(i%10 == 0)
			{
				ZeroMemory(buff, MAX_EXPORT_TEMP);
				sprintf(buff, "%c", 10);
				fwrite(buff, 5, 1, fp);
			}
		}
		
		ZeroMemory(buff, MAX_EXPORT_TEMP);
		sprintf(buff, "};%c%c",10,10);
		fwrite(buff, 5, 1, fp);

		fclose(fp);
		delete []Temp_Obj;
	}
}
