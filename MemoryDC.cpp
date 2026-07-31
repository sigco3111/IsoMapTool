// MemoryDC.cpp: implementation of the CMemoryDC class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MemoryDC.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CImgDCFromFile::CImgDCFromFile()
{
	m_pDeviceContextBitmapImg = NULL;
	memset(&m_BitmapInfo,0,sizeof(BITMAP)) ;
}

CImgDCFromFile::~CImgDCFromFile()
{
	ReleaseImgDCObjectMakedFromFile();
}



void CImgDCFromFile::LoadBmpFromFile(CDC *pDC, CString FileName)
{
	ASSERT(!m_pDeviceContextBitmapImg);

	
	if(CreateCompatibleDC(pDC)==0) //CreateCompatibleDC(pDC) : CDC의 멤버 함수
	{
		ASSERT(0);
	}

	HINSTANCE hInstance=NULL;
	hInstance = AfxGetInstanceHandle();
	ASSERT(hInstance);
	
	HBITMAP hBitmap = NULL;
	hBitmap= (HBITMAP)::LoadImage(	hInstance,
									FileName ,
									IMAGE_BITMAP,0,0,
									LR_LOADFROMFILE
									);		
	ASSERT(hBitmap!=NULL);

	
	if(m_BitmapImg.Attach(hBitmap)==0)
	{
		ASSERT(0);
	}
	
	
	//
	if(m_BitmapImg.GetObject(sizeof(BITMAP),&m_BitmapInfo)==0)
	{
		ASSERT(0);
	}

	m_pDeviceContextBitmapImg = SelectObject(&m_BitmapImg);
	
	ASSERT(m_pDeviceContextBitmapImg); 
	
}

void CImgDCFromFile::ReleaseImgDCObjectMakedFromFile()
{
	if(IsInstalled())
	{
		SelectObject(m_pDeviceContextBitmapImg);
		//TRACE("SelectObject(m_pDeviceContextBitmapImg)\n");
		
		m_pDeviceContextBitmapImg = NULL;
		
		m_BitmapImg.DeleteObject();
		//HBITMAP hBitmap =(HBITMAP) m_BitmapImg.Detach();
		//DeleteObject(hBitmap);
		//비트맵 소멸은 두가지 중 한 방법

		DeleteDC();
		ZeroMemory(&m_BitmapInfo,sizeof(BITMAP) );
	}
}

BOOL CImgDCFromFile::IsInstalled()
{
	if(m_pDeviceContextBitmapImg)
		return true;
	else
		return false;

}
LONG CImgDCFromFile::GetHeight()
{
	return m_BitmapInfo.bmHeight;

}
LONG CImgDCFromFile::GetWidth()
{
	return m_BitmapInfo.bmWidth;

}


bool CImgDCFromFile::SaveBmpFile(CString fileName)
{

	if(IsInstalled())
	{
		 DWORD dwCount = m_BitmapInfo.bmWidthBytes * m_BitmapInfo.bmHeight;
		
		 m_BitmapInfo.bmBits = new BYTE[dwCount]; 
		 	
		 if(m_BitmapImg.GetBitmapBits( dwCount, m_BitmapInfo.bmBits ))
		 {
			 //SelectObject(m_pDeviceContextBitmapImg);
			
			 CFile saveFile(fileName, CFile::modeWrite|CFile::modeCreate   );

			 
			 BITMAPFILEHEADER  FileHeader;
	
			
			 FileHeader.bfOffBits    = 54;
			 FileHeader.bfReserved1  =0;
			 FileHeader.bfReserved2  =0;
			 FileHeader.bfSize       = 0 ;
			 
			 FileHeader.bfType=0x4D42;
		
			 saveFile.Write(&FileHeader,sizeof(BITMAPFILEHEADER));
	
	
			BITMAPINFOHEADER bmih;
			
			bmih.biBitCount      =24;
			bmih.biClrImportant  =0;
			bmih.biClrUsed       =0;
			bmih.biCompression   =0;
			bmih.biHeight        = m_BitmapInfo.bmHeight;
			bmih.biPlanes        =1;
			bmih.biSize          = sizeof(BITMAPINFOHEADER)  ;
			bmih.biSizeImage     = 0;
			bmih.biWidth         =m_BitmapInfo.bmWidth;
			bmih.biXPelsPerMeter =0;
			bmih.biYPelsPerMeter =0;
	
			saveFile.Write(&bmih,sizeof(BITMAPINFOHEADER));//sizeof(BITMAPINFOHEADER)
			
			
			BYTE* pSrc;
			pSrc = (BYTE*)m_BitmapInfo.bmBits  + m_BitmapInfo.bmWidthBytes*(m_BitmapInfo.bmHeight-1)  ;
			
			for( int i=0 ; i<m_BitmapInfo.bmHeight ;++i)
			{
				saveFile.Write(pSrc ,m_BitmapInfo.bmWidthBytes);
				
				pSrc -= m_BitmapInfo.bmWidthBytes;
   			}
			
			
			
			
			saveFile.Close();
			 
			 
			 delete[]  m_BitmapInfo.bmBits;	 
	
			 m_BitmapInfo.bmBits = NULL;

			 //SelectObject(m_BitmapImg);
	
			 return true;
		 }
		 
		 delete [] m_BitmapInfo.bmBits;
		 m_BitmapInfo.bmBits = NULL;
		 ASSERT(false);
	 
	}
	
	ASSERT(false);
	return false;


}










//////////////////////////////////////////////////////////////






CImgDCFromFileForMap::CImgDCFromFileForMap()
{
}
CImgDCFromFileForMap::~CImgDCFromFileForMap()
{
}

void CImgDCFromFileForMap::DrawGrid(CPoint startPoint,CSize GridSize, COLORREF color, BYTE Gridtype)
{	
	ASSERT(IsInstalled());

	
	
	SetROP2( R2_XORPEN );
	//R2_XORPEN		Pixel is a combination of the colors that are in the pen 
	//				or in the screen, 
	//				but not in both (final pixel = pen XOR screen pixel).



	CPen Pen;
	switch(Gridtype)
	{
	case 0:
		Pen.CreatePen(PS_DOT,0,color);
		break;
		
	case 1:
		Pen.CreatePen(PS_SOLID,0,color);
		break;
		
	default:
		break;
	}
	CPen* oldpen     = (CPen*)SelectObject(&Pen);
	CBrush* oldbrush = (CBrush*)SelectStockObject(HOLLOW_BRUSH);   
	int countx = (GetWidth()-startPoint.x)  / GridSize.cx + 1;
	int county = (GetHeight()-startPoint.y) / GridSize.cy + 1;
	
	
	
	//SetBkColor( color);
	SetBkMode(TRANSPARENT);
	
	for(int i=0;i<countx;++i)
	{
		for(int j=0;j<county;++j)
		{
			Rectangle(GridSize.cx*i+startPoint.x, GridSize.cy*j +startPoint.y,GridSize.cx*(i+1)+1,GridSize.cy*(j+1)+1);
		}
	}
	
	SelectObject(oldpen);
	SelectObject(oldbrush);
	
	DeleteObject(Pen);
}






void CImgDCFromFileForMap::DrawLozengeGrid(CSize GridSize, COLORREF color, BYTE Gridtype)
{	
	ASSERT(IsInstalled());

	
	
	SetROP2( R2_XORPEN );
	//R2_XORPEN		Pixel is a combination of the colors that are in the pen 
	//				or in the screen, 
	//				but not in both (final pixel = pen XOR screen pixel).



	CPen Pen;
	switch(Gridtype)
	{
	case 0:
		Pen.CreatePen(PS_DOT,0,color);
		break;
		
	case 1:
		Pen.CreatePen(PS_SOLID,0,color);
		break;
		
	default:
		break;
	}
	CPen* oldpen     = (CPen*)SelectObject(&Pen);
	CBrush* oldbrush = (CBrush*)SelectStockObject(HOLLOW_BRUSH);   
	
	int countx = GetWidth()  / GridSize.cx ;
	int county = GetHeight() / GridSize.cy ;
	
	
	
	//SetBkColor( color);
	SetBkMode(TRANSPARENT);
	
	
	
//2-4 분면 그리기 

	CPoint startPoint;
	CPoint endPoint;
	
	for(int i=0;i<countx;++i)//끝나는 점 x와 시작점 y가 일정한값
	{
		startPoint.x = GridSize.cx * i ;//
		startPoint.y = 0;
		endPoint.x   = GetWidth()-1;
		endPoint.y   = (countx-i)*GridSize.cy -1;//

		MoveTo(startPoint);
		LineTo(endPoint);
	}
	for(i=0;i< county-countx-1; i++)//시작점 x와 끝나는 점x가 일정 
	{
		startPoint.x = 0;
		startPoint.y = (GridSize.cy) * (i+1) ; //
		endPoint.x   = GetWidth()-1;
		endPoint.y   = GetHeight()- 1 - GridSize.cy *((county-countx-1)-i  );//
			
		MoveTo(startPoint);
		LineTo(endPoint);	
	
	}

	
	for( i=0;i<county -(county - countx);++i)//시작점 x와 끝나는 점 y가 일정 
	{
		startPoint.x = 0;
		startPoint.y = (county - countx)*GridSize.cy + i*GridSize.cy ;   //
		endPoint.x   = GetWidth()-i*GridSize.cx;       //
		endPoint.y   = GetHeight()- 1;

		MoveTo(startPoint);
		LineTo(endPoint);
	}
	
	
//2-4 분면 그리기	
	
	
	
	
//3-1 분면 그리기 

	

	for(i=0;i<countx;++i)//시작점 점 x와 끝나는 점 y가 일정한값
	{
		startPoint.x =  0;//
		startPoint.y = GridSize.cy * (i+1);
		endPoint.x   = GridSize.cx * (i+1) ;
		endPoint.y   = 0;//

		MoveTo(startPoint);
		LineTo(endPoint);
	}
	                                 
	
	for(i=0;i< county-countx-1; i++)//시작점 x와 끝나는 점x가 일정 
	{   
		startPoint.x = 0;
		startPoint.y = GridSize.cy * (countx+1)  + GridSize.cy * i ; //
		endPoint.x   = GetWidth()-1;
		endPoint.y   = GridSize.cy*(i+1);
			
		MoveTo(startPoint);
		LineTo(endPoint);	
	
	}

	
	for( i=0;i< countx ; ++i)//시작점 y와 끝나는 점 x가 일정 
	{
		startPoint.x = i * GridSize.cx;
		startPoint.y = GetHeight() - 1  ;   //
		endPoint.x   = GetWidth() - 1;       //
		endPoint.y   = (county - countx)*GridSize.cy + i*GridSize.cy;

		MoveTo(startPoint);
		LineTo(endPoint);
	}

//3-1 분면 그리기	
	
	
	
	
	
	SelectObject(oldpen);
	SelectObject(oldbrush);
	
	DeleteObject(Pen);
}











//////////////////////////////////////////////////////////////////////////////















////////////////////////////////////////////////////////////////////////////////////////
CImgDCBlank::CImgDCBlank()
{
	this->m_hDC = NULL;
	memset(&m_BitmapInfo,0,sizeof(BITMAP) );        

}
CImgDCBlank::~CImgDCBlank() 
{
	if(IsDataSetted())
	{
		ReleaseImgBlankDC();
	}

}

void CImgDCBlank::CreateDC(CDC* pDC,CSize DCSize)
{
	ASSERT(!IsDataSetted());
	
	if(CreateCompatibleDC(pDC)==0)
	{
		ASSERT(false);
	
	}


	if(m_Bitmap.CreateCompatibleBitmap(pDC,DCSize.cx,DCSize.cy)==0)
	{
		ASSERT(FALSE);
	}
	
	m_Bitmap.GetObject(sizeof(BITMAP),&m_BitmapInfo);

	m_pDeviceContextBitmapImg = SelectObject(&m_Bitmap);
	
	ASSERT(m_pDeviceContextBitmapImg );
	
	ASSERT(PatBlt(0,0,DCSize.cx,DCSize.cy,BLACKNESS));
	
	


}
BOOL CImgDCBlank::IsDataSetted()
{
	return ((this->m_hDC && m_pDeviceContextBitmapImg)  ? true : false) ;
}
void CImgDCBlank::ReleaseImgBlankDC()
{
	

	if(IsDataSetted())
	{
		TRACE("CImgDCBlank::ReleaseImgBlankDC() \n");		
		
		SelectObject(m_pDeviceContextBitmapImg);
			
		m_Bitmap.DeleteObject();
		
				
		m_pDeviceContextBitmapImg =NULL;
		
		DeleteDC();	
	
		//this->m_hDC = NULL;
		memset(&m_BitmapInfo,0,sizeof(BITMAP) );
	}



}

long CImgDCBlank::GetHeight()
{
	ASSERT(IsDataSetted());
	return m_BitmapInfo.bmHeight;
}
long CImgDCBlank::GetWidth()
{
	ASSERT(IsDataSetted());
	return m_BitmapInfo.bmWidth;
}	

void CImgDCBlank::ClearWithWhite()
{
	ASSERT(IsDataSetted());
	ASSERT(PatBlt(0,0,GetWidth(), GetHeight(),WHITENESS));
}

void CImgDCBlank::ClearWithBlack()
{
	ASSERT(IsDataSetted());
	ASSERT(PatBlt(0,0,GetWidth(), GetHeight(),BLACKNESS));
}
bool CImgDCBlank::SaveBmpFile(CString fileName)
{
	if(IsDataSetted())
	{
		DWORD dwCount = m_BitmapInfo.bmWidthBytes * m_BitmapInfo.bmHeight;
		m_BitmapInfo.bmBits = new BYTE[dwCount]; 
		
		if(m_Bitmap.GetBitmapBits( dwCount, m_BitmapInfo.bmBits ))
		{
			 //SelectObject(m_pDeviceContextBitmapImg);
			
			CFile saveFile(fileName, CFile::modeWrite|CFile::modeCreate   );
			
			BITMAPFILEHEADER  FileHeader;
				
			FileHeader.bfOffBits    = 54;
			FileHeader.bfReserved1  =0;
			FileHeader.bfReserved2  =0;
			FileHeader.bfSize       = 0 ;
			FileHeader.bfType=0x4D42;
			
			saveFile.Write(&FileHeader,sizeof(BITMAPFILEHEADER));
		
			BITMAPINFOHEADER bmih;
			
			bmih.biBitCount      =24;
			bmih.biClrImportant  =0;
			bmih.biClrUsed       =0;
			bmih.biCompression   =0;
			bmih.biHeight        = m_BitmapInfo.bmHeight;
			bmih.biPlanes        =1;
			bmih.biSize          = sizeof(BITMAPINFOHEADER)  ;
			bmih.biSizeImage     = 0;
			bmih.biWidth         =m_BitmapInfo.bmWidth;
			bmih.biXPelsPerMeter =0;
			bmih.biYPelsPerMeter =0;

			saveFile.Write(&bmih,sizeof(BITMAPINFOHEADER));//sizeof(BITMAPINFOHEADER)
						
			BYTE* pSrc;
			pSrc = (BYTE*)m_BitmapInfo.bmBits  + m_BitmapInfo.bmWidthBytes*(m_BitmapInfo.bmHeight-1)  ;
			
			for( int i=0 ; i<m_BitmapInfo.bmHeight ;++i)
			{
				saveFile.Write(pSrc ,m_BitmapInfo.bmWidthBytes);
				pSrc -= m_BitmapInfo.bmWidthBytes;
   			}
			
			saveFile.Close();
						 
			 delete[]  m_BitmapInfo.bmBits;	 
			 m_BitmapInfo.bmBits = NULL;

			 //SelectObject(m_BitmapImg);
			 return true;
		 }
		 
		 delete [] m_BitmapInfo.bmBits;
		 m_BitmapInfo.bmBits = NULL;
		 ASSERT(false);
	 
	}
	ASSERT(false);
	return false;



}



//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////


CImgDCFormBlankDCForMap::CImgDCFormBlankDCForMap()
{
}
CImgDCFormBlankDCForMap::~CImgDCFormBlankDCForMap()
{
}

void CImgDCFormBlankDCForMap::DrawGrid(CSize GridSize, COLORREF color, BYTE Gridtype)
{	
	ASSERT(IsDataSetted());

	
	SetROP2( R2_XORPEN );
	//R2_XORPEN		Pixel is a combination of the colors that are in the pen 
	//				or in the screen, 
	//				but not in both (final pixel = pen XOR screen pixel).

	CPen Pen;
	switch(Gridtype)
	{
	case PS_DOT:
		Pen.CreatePen(PS_DOT,0,color);
		break;
		
	case PS_SOLID:
		Pen.CreatePen(PS_SOLID,0,color);
		break;
		
	default:
		break;
	}
	CPen* oldpen     = (CPen*)SelectObject(&Pen);
	CBrush* oldbrush = (CBrush*)SelectStockObject(HOLLOW_BRUSH);   
	int countx = GetWidth()  / GridSize.cx + 1;
	int county = GetHeight() / GridSize.cy + 1;
	
	//SetBkColor( color);
	SetBkMode(TRANSPARENT);

	for(int i=0;i<countx;++i)
	{
		for(int j=0;j<county;++j)
		{
			Rectangle(GridSize.cx*i, GridSize.cy*j,GridSize.cx*(i+1)+1,GridSize.cy*(j+1)+1);
		}
	}
	
	SelectObject(oldpen);
	SelectObject(oldbrush);
	
	DeleteObject(Pen);
}





////////////////////////////////////////////////////////////////////////





CImgDCFromFileForSpr::CImgDCFromFileForSpr()
{
}
CImgDCFromFileForSpr::~CImgDCFromFileForSpr()
{
}


CRect CImgDCFromFileForSpr::GetImgBoundaryFromPoint(CPoint point, COLORREF Color)
{
	CRect rect;
	rect.left = point.x-1;
	rect.right = point.x+1;
	rect.top  = point.y-1;
	rect.bottom = point.y+1;

	bool top = false;
	bool bottom = false;
	bool left = false;
	bool right = false;

	while(!(top&&bottom&&left&&right))
	{
		top =    IsTopBoundaryFromPoint(rect,Color);
		bottom = IsBottomBoundaryFromPoint(rect,Color);
		left =   IsLeftBoundaryFromPoint(rect,Color);
		right =  IsRightBoundaryFromPoint(rect,Color);

		if(!top)
			rect.top --;
		if(!bottom)
			rect.bottom ++;
		if(!left)
			rect.left --;
		if(!right)
			rect.right ++;
	}

	rect.top += 1;
	rect.left += 1;
    if(rect.Size() == CSize(1,1))
		return CRect(0,0,0,0);
	return rect;
}

BOOL CImgDCFromFileForSpr::CompareRowLineColor(CPoint startPoint, CPoint endPoint, COLORREF compareColor)
{
	for(int x = startPoint.x;x<endPoint.x;x++)
	{
		if(compareColor != GetPixel(x,startPoint.y))
			return true;
	}
	return false;
}

BOOL CImgDCFromFileForSpr::CompareColumLineColor(CPoint startPoint, CPoint endPoint, COLORREF compareColor)
{
	for(int y = startPoint.y;y<endPoint.y;y++)
	{
		if(compareColor != GetPixel(startPoint.x,y))
			return true;
	}
	return false;
	
}


bool CImgDCFromFileForSpr::IsTopBoundaryFromPoint(CRect rect,COLORREF color)
{
	CPoint StartPoint(rect.left,rect.top);
	CPoint EndPoint(rect.right,rect.top);
    

	return !CompareRowLineColor(StartPoint,EndPoint,color);
}

bool CImgDCFromFileForSpr::IsLeftBoundaryFromPoint(CRect rect,COLORREF color)
{
	CPoint StartPoint(rect.left,rect.top);
	CPoint EndPoint(rect.left,rect.bottom);
    
	return !CompareColumLineColor(StartPoint,EndPoint,color);
}

bool CImgDCFromFileForSpr::IsRightBoundaryFromPoint(CRect rect,COLORREF color)
{
	CPoint StartPoint(rect.right,rect.top);
	CPoint EndPoint(rect.right,rect.bottom);
    
	return !CompareColumLineColor(StartPoint,EndPoint,color);
}

bool CImgDCFromFileForSpr::IsBottomBoundaryFromPoint(CRect rect,COLORREF color)
{
	CPoint StartPoint(rect.left,rect.bottom);
	CPoint EndPoint(rect.right,rect.bottom);
    
	return !CompareRowLineColor(StartPoint,EndPoint,color);
}



/////////////////////////////////////////////////////////////////////////////////////////

CRect CImgDCFromFileForSpr::GetImgBoundaryFromRect(CRect rect, COLORREF color)
{
	CRect ReturnRect;

	long top =    ReturnHBoundaryFromRect(rect,TOP,color); 
	long bottom = ReturnHBoundaryFromRect(rect,BOTTOM,color); 
	long left =   ReturnVBoundaryFromRect(rect,LEFT,color);
	long right =  ReturnVBoundaryFromRect(rect,RIGHT,color);

	if((top==0)||(bottom==0)||(left==0)||(right==0))
	{
		ReturnRect.top = 0;
		ReturnRect.bottom = 0;
		ReturnRect.left = 0;
		ReturnRect.right = 0;
	}
	else
	{
		ReturnRect.top = top;
		ReturnRect.bottom = bottom+1;
		ReturnRect.left = left;
		ReturnRect.right = right+1;
	}
	return ReturnRect;
}

long CImgDCFromFileForSpr::ReturnHBoundaryFromRect(CRect rect, int Ops,COLORREF color)
{

	CPoint StartPoint, EndPoint;
	CPoint CheckStartPoint, CheckEndPoint;

	StartPoint.x = rect.left;
	EndPoint.x = rect.right;

	CheckStartPoint.x = rect.left;
	CheckEndPoint.x = rect.right;

	
	switch(Ops)
	{
	case TOP:
		{
			CheckStartPoint.y = rect.top-1;
			CheckEndPoint.y = rect.top-1;

			if(CompareRowLineColor(CheckStartPoint,CheckEndPoint,color))
				return 0;

			for(int y = rect.top;y<rect.bottom;y++)
			{
				StartPoint.y = y;
				EndPoint.y = y;

				if(CompareRowLineColor(StartPoint,EndPoint,color))
					return y;
			}
			break;
		}
	case BOTTOM:
		{
			CheckStartPoint.y = rect.bottom+1;
			CheckEndPoint.y = rect.bottom+1;

			if(CompareRowLineColor(CheckStartPoint,CheckEndPoint,color))
				return 0;

			for(int y = rect.bottom;y>rect.top;y--)
			{
                StartPoint.y = y;
				EndPoint.y = y;

				if(CompareRowLineColor(StartPoint,EndPoint,color))
					return y;
			}
			break;
		}
	}
	return 0;
}

long CImgDCFromFileForSpr::ReturnVBoundaryFromRect(CRect rect, int Ops,COLORREF color)
{
	CPoint StartPoint, EndPoint;
	CPoint CheckStartPoint, CheckEndPoint;

	StartPoint.y = rect.top;
	EndPoint.y = rect.bottom;

	CheckStartPoint.y = rect.top;
	CheckEndPoint.y = rect.bottom;

	
	switch(Ops)
	{
	case LEFT:
		{
			CheckStartPoint.x = rect.left-1;
			CheckEndPoint.x = rect.left-1;

			if(CompareColumLineColor(CheckStartPoint,CheckEndPoint,color))
				return 0;

			for(int x = rect.left;x<rect.right;x++)
			{
				StartPoint.x = x;
				EndPoint.x = x;

				if(CompareColumLineColor(StartPoint,EndPoint,color))
					return x;
			}
			break;
		}
	case RIGHT:
		{
			CheckStartPoint.x = rect.right+1;
			CheckEndPoint.x = rect.right+1;

			if(CompareColumLineColor(CheckStartPoint,CheckEndPoint,color))
				return 0;

			for(int x = rect.right;x>rect.left;x--)
			{
                StartPoint.x = x;
				EndPoint.x = x;

				if(CompareColumLineColor(StartPoint,EndPoint,color))
					return x;
			}
			break;
		}
	}
	return 0;
}







void CImgDCFromFileForSpr::ExtractShape(CDC *pDC, CRect rect, COLORREF color)
{
	bool bFlag = false;
	for(int y = rect.top;y<=rect.bottom;y++)
	{
		for(int x = rect.left;x<=rect.right;x++)
		{
			if(((GetPixel(x-1,y) != color)||
			   (GetPixel(x+1,y) != color)||
			   (GetPixel(x,y-1) != color)||
			   (GetPixel(x,y+1) != color))&&GetPixel(x,y) == color)
			   
			   pDC->SetPixel(x,y,RGB(0,0,255));
		}
	}

}

void CImgDCFromFileForSpr::DrawTransparent(CDC *pOutPutDC,RECT destRect,POINT srcPoint, COLORREF crColor)
{
        
    SIZE srcImgsize  = {destRect.right - destRect.left, destRect.bottom - destRect.top};
     
        
    // Create a second memory DC (dcAnd) and in it create an AND mask
    
	CDC BlackForeGroundAndDC;
    BlackForeGroundAndDC.CreateCompatibleDC(pOutPutDC);
    
    CBitmap WhiteBlackBitmap;
    WhiteBlackBitmap.CreateBitmap(srcImgsize.cx, srcImgsize.cy, 1, 1, NULL);//마스크 값 
    
	CBitmap *pOldWhiteBlackBitmap= BlackForeGroundAndDC.SelectObject(&WhiteBlackBitmap);

	SetBkColor(crColor);	

	BlackForeGroundAndDC.BitBlt(0,0, srcImgsize .cx, srcImgsize .cy, this , srcPoint.x, srcPoint.y,
			SRCCOPY);

	CDC BackTempDC;
    BackTempDC.CreateCompatibleDC(pOutPutDC);
    
    CBitmap TempBackBitmap;
    TempBackBitmap.CreateCompatibleBitmap(pOutPutDC,srcImgsize.cx, srcImgsize.cy );//마스크 값 
    
	CBitmap *pOldTempBackBitmap = BackTempDC.SelectObject(&TempBackBitmap);
	
	
	BackTempDC.BitBlt(0 ,0, srcImgsize .cx, srcImgsize .cy, pOutPutDC, destRect.left,destRect.top,
			SRCCOPY);
	BackTempDC.BitBlt(0 ,0, srcImgsize .cx, srcImgsize .cy, &BlackForeGroundAndDC, 0, 0,
			SRCAND);
	
	CDC SrcTempDC;
    SrcTempDC.CreateCompatibleDC(pOutPutDC);
    
    CBitmap TempSrcBitmap;
    TempSrcBitmap.CreateCompatibleBitmap(pOutPutDC,srcImgsize.cx, srcImgsize.cy );//마스크 값 
    
	CBitmap *pOldTempSrcBitmap = SrcTempDC.SelectObject(&TempSrcBitmap);
	
	
	SrcTempDC.BitBlt(0 ,0, srcImgsize .cx, srcImgsize .cy, this , srcPoint.x, srcPoint.y,
			SRCCOPY);
	
	BlackForeGroundAndDC.PatBlt(0,0, srcImgsize .cx, srcImgsize .cy,  DSTINVERT);
	SrcTempDC.BitBlt(0 ,0, srcImgsize .cx, srcImgsize .cy,&BlackForeGroundAndDC, 0, 0,
			SRCAND);
	
	
	BackTempDC.BitBlt(0 ,0, srcImgsize .cx, srcImgsize .cy,  &SrcTempDC,0 ,0,
			SRCPAINT);


	pOutPutDC->BitBlt(destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, &BackTempDC,0 ,0, SRCCOPY);
	
	
	SrcTempDC.SelectObject (pOldTempSrcBitmap );
    SrcTempDC.DeleteDC();
	TempSrcBitmap.DeleteObject();
	
	
	BackTempDC.SelectObject (pOldTempBackBitmap );
    BackTempDC.DeleteDC();
	TempBackBitmap.DeleteObject();
	
	
	
	BlackForeGroundAndDC.SelectObject (pOldWhiteBlackBitmap );
    BlackForeGroundAndDC.DeleteDC();
	WhiteBlackBitmap.DeleteObject();
}










//////////////////////////////////////////////////////////

CImgDCFromRes::CImgDCFromRes ()
{
}
CImgDCFromRes::~CImgDCFromRes ()
{
	ReleaseResImgDC();
}

	
	
void CImgDCFromRes::LoadFromRes(CDC* pDC,DWORD idResource)
{
	ASSERT(!IsDataSetted());
	
	CreateCompatibleDC(pDC);


	if(m_Bitmap.LoadBitmap(idResource)==0)
	{
		ASSERT(FALSE);
	}
	
	m_Bitmap.GetObject(sizeof(BITMAP),&m_BitmapInfo);

	m_pDeviceContextBitmapImg = SelectObject(&m_Bitmap);
	
	ASSERT(m_pDeviceContextBitmapImg );
	
	

}
BOOL CImgDCFromRes::IsDataSetted()
{
	return ((this->m_hDC && m_pDeviceContextBitmapImg)  ? true : false) ;
}
void CImgDCFromRes::ReleaseResImgDC()
{

	TRACE("CImgDCBlank::ReleaseImgBlankDC() \n");
	if(IsDataSetted())
	{
		
		
		SelectObject(m_pDeviceContextBitmapImg);
			
		m_Bitmap.DeleteObject();
		
				
		m_pDeviceContextBitmapImg =NULL;
		
		DeleteDC();	
	
		this->m_hDC = NULL;
		memset(&m_BitmapInfo,0,sizeof(BITMAP) );
	}

}

LONG CImgDCFromRes::GetHeight()
{
	ASSERT(IsDataSetted());
	return m_BitmapInfo.bmHeight;

}
LONG CImgDCFromRes::GetWidth()
{

	ASSERT(IsDataSetted());
	return m_BitmapInfo.bmWidth;


}

///////////////////////////////////////////////////////////////////////////







/*

void DrawTransparent(HDC hOutPutDC,RECT destRect, HDC hSrcDC ,POINT srcPoint, COLORREF crColor)
{

	SIZE srcImgsize  = {destRect.right - destRect.left, destRect.bottom - destRect.top};
 
    
	HDC hBlackForeGroundAndDC;
    hBlackForeGroundAndDC = CreateCompatibleDC(hOutPutDC);
    
    HBITMAP hWhiteBlackBitmap;
    hWhiteBlackBitmap = CreateBitmap(srcImgsize.cx, srcImgsize.cy, 1, 1, NULL);//and  마스크 값 
    
	HBITMAP hOldWhiteBlackBitmap= (HBITMAP)SelectObject(hBlackForeGroundAndDC, hWhiteBlackBitmap);
	// Create a memory DC (dcAnd) and in it create an AND mask

    
	HDC hBackTempDC;
    hBackTempDC = CreateCompatibleDC(hOutPutDC);
    
    HBITMAP hTempBackBitmap;
    hTempBackBitmap = CreateCompatibleBitmap(hOutPutDC,srcImgsize.cx, srcImgsize.cy );
    
	HBITMAP hOldTempBackBitmap = (HBITMAP)SelectObject(hBackTempDC, hTempBackBitmap);



	HDC hSrcTempDC;
    hSrcTempDC = CreateCompatibleDC(hOutPutDC);
    
    HBITMAP hTempSrcBitmap;
    hTempSrcBitmap = CreateCompatibleBitmap(hOutPutDC,srcImgsize.cx, srcImgsize.cy ); 
    
	HBITMAP hOldTempSrcBitmap = (HBITMAP)SelectObject(hSrcTempDC, hTempSrcBitmap);

	
	
	//BitBlt (hOutPutDC, destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, hBlackForeGroundAndDC,0 ,0, SRCCOPY);


		
	
	SetBkColor (hSrcDC ,crColor);
	
	BitBlt (hBlackForeGroundAndDC, 0,0, srcImgsize .cx, srcImgsize .cy, hSrcDC , srcPoint.x, srcPoint.y,
			SRCCOPY);
	
	//BitBlt (hOutPutDC, destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, hBlackForeGroundAndDC,0 ,0, SRCCOPY);


	

	BitBlt (hBackTempDC,0 ,0, srcImgsize .cx, srcImgsize .cy, hOutPutDC, destRect.left,destRect.top,
			SRCCOPY);

	//BitBlt (hOutPutDC, 0,0, srcImgsize .cx, srcImgsize .cy, hBackTempDC,0 ,0, SRCCOPY);


	BitBlt (hBackTempDC,0 ,0, srcImgsize .cx, srcImgsize .cy, hBlackForeGroundAndDC, 0, 0,
			SRCAND);
	
	//BitBlt (hOutPutDC, 0,0, srcImgsize .cx, srcImgsize .cy, hBackTempDC, 0, 0, SRCCOPY);


	
	
	BitBlt (hSrcTempDC,0 ,0, srcImgsize .cx, srcImgsize .cy, hSrcDC , srcPoint.x, srcPoint.y,
			SRCCOPY);
	//BitBlt (hOutPutDC, destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, hSrcTempDC, 0, 0, SRCCOPY);

	
	PatBlt (hBlackForeGroundAndDC, 0,0, srcImgsize .cx, srcImgsize .cy,  DSTINVERT);
	//BitBlt (hOutPutDC, destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, hBlackForeGroundAndDC, 0, 0, SRCCOPY);
	
	BitBlt (hSrcTempDC,0 ,0, srcImgsize .cx, srcImgsize .cy, hBlackForeGroundAndDC, 0, 0,
			SRCAND);
	//BitBlt (hOutPutDC, destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, hSrcTempDC, 0, 0, SRCCOPY);
	
	BitBlt (hBackTempDC,0 ,0, srcImgsize .cx, srcImgsize .cy,  hSrcTempDC,0 ,0,
			SRCPAINT);
	
	BitBlt (hOutPutDC, destRect.left,destRect.top, srcImgsize .cx, srcImgsize .cy, hBackTempDC, 0, 0, SRCCOPY);

	SelectObject (hSrcTempDC,hOldTempSrcBitmap );
    DeleteDC(hSrcTempDC);
	DeleteObject(hTempSrcBitmap );
	
	
	SelectObject (hBackTempDC,hOldTempBackBitmap );
    DeleteDC(hBackTempDC);
	DeleteObject(hTempBackBitmap );
	
	
	
	SelectObject (hBlackForeGroundAndDC,hOldWhiteBlackBitmap );
    DeleteDC(hBlackForeGroundAndDC);
	DeleteObject(hWhiteBlackBitmap );

}
*/
