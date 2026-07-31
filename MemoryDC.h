// MemoryDC.h: interface for the CMemoryDC class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MEMORYDC_H__43C11761_2664_11D4_8E24_0000B4C456B3__INCLUDED_)
#define AFX_MEMORYDC_H__43C11761_2664_11D4_8E24_0000B4C456B3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CImgDCBlank : public CDC  
{
public:	
	
	CImgDCBlank();
	virtual ~CImgDCBlank();	
	
	void CreateDC(CDC* pDC,CSize DCSize);
	BOOL IsDataSetted();
	void ReleaseImgBlankDC();

	LONG GetHeight();
	LONG GetWidth();

	void ClearWithWhite();
	void ClearWithBlack();
		
	bool SaveBmpFile(CString fileName);



private:	
	CBitmap  m_Bitmap;
	CBitmap       * m_pDeviceContextBitmapImg ;
	BITMAP        m_BitmapInfo;	
};


class CImgDCFromFile : public CDC  
{
public:
	void LoadBmpFromFile(CDC *pDC, CString FileName);
	CImgDCFromFile();
	virtual ~CImgDCFromFile();
	
	BOOL IsInstalled();
	void ReleaseImgDCObjectMakedFromFile();


	LONG GetHeight();
	LONG GetWidth();

	
	CBitmap         m_BitmapImg;
	CBitmap       * m_pDeviceContextBitmapImg ;
	BITMAP          m_BitmapInfo;

	bool            SaveBmpFile(CString fileName);
};

////////////////////////////////////////////////

class CImgDCFromFileForMap : public CImgDCFromFile 
{
public:
	CImgDCFromFileForMap();
	~CImgDCFromFileForMap();

	void DrawGrid(CPoint startPoint,CSize GridSize, COLORREF color, BYTE Gridtype);
	void DrawLozengeGrid(CSize GridSize, COLORREF color, BYTE Gridtype);
};

//////////////////////////////////////////////////////////

class CImgDCFromFileForSpr : public CImgDCFromFile   
{
public:
	
	
	CImgDCFromFileForSpr();
	virtual ~CImgDCFromFileForSpr();

	void DrawTransparent(CDC *pOutPutDC,RECT destRect,POINT srcPoint, COLORREF crColor);
	
	void ExtractShape(CDC *pDC, CRect rect, COLORREF color);

	CRect GetImgBoundaryFromPoint(CPoint point, COLORREF Color=0x00FFFFFF);
	//한점의 좌표로 부터 캐릭터를 둘러싸는 사각 경계선 추출 
	CRect GetImgBoundaryFromRect(CRect rect, COLORREF color);

private:

	#define TOP        1
	#define BOTTOM     2
	#define LEFT       3
	#define RIGHT      4
	
	bool IsTopBoundaryFromPoint(CRect rect,COLORREF color);
	bool IsBottomBoundaryFromPoint(CRect rect,COLORREF color);
	bool IsLeftBoundaryFromPoint(CRect rect,COLORREF color);
	bool IsRightBoundaryFromPoint(CRect rect,COLORREF color);

	long ReturnHBoundaryFromRect(CRect rect, int Ops,COLORREF color);
	long ReturnVBoundaryFromRect(CRect rect, int Ops,COLORREF color);
	
	BOOL CompareColumLineColor(CPoint startPoint  , CPoint endPoint ,COLORREF compareColor);
	//세로선 상에서 주어진 칼라 이외의 색상이 있는가를 체크   
	BOOL CompareRowLineColor(CPoint startPoint  , CPoint endPoint ,COLORREF compareColor);
	//가로선 상에서 주어진 칼라 이외의 색상이 있는가를 체크	
};

class CImgDCFormBlankDCForMap: public CImgDCBlank   
{
public:
	
	CImgDCFormBlankDCForMap();
	virtual ~CImgDCFormBlankDCForMap();
	void DrawGrid(CSize GridSize, COLORREF color, BYTE Gridtype);
};

class CImgDCFromRes : public CDC  
{
public:

	CImgDCFromRes ();
	virtual ~CImgDCFromRes ();
	
	
	void CImgDCFromRes::LoadFromRes(CDC* pDC,DWORD idResource);
	BOOL IsDataSetted();
	void ReleaseResImgDC();

	LONG GetHeight();
	LONG GetWidth();

	BITMAP        m_BitmapInfo;

private:	
	CBitmap  m_Bitmap;
	CBitmap       * m_pDeviceContextBitmapImg ;
	
};

#endif // !defined(AFX_MEMORYDC_H__43C11761_2664_11D4_8E24_0000B4C456B3__INCLUDED_)
