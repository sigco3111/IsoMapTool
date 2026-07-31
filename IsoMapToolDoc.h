// IsoMapToolDoc.h : interface of the CIsoMapToolDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_ISOMAPTOOLDOC_H__7042F816_7874_4056_859C_79262EEE99EC__INCLUDED_)
#define AFX_ISOMAPTOOLDOC_H__7042F816_7874_4056_859C_79262EEE99EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define	MapArrMax_X	1000
#define	MapArrMax_Y	1000
#define	OBJ_MAX		255

struct ObjHead
{
	int		x;
	int		y;
	CRect	SorRt;	//오브젝트 크기
	BYTE	Type;
};

struct ObjNode
{
	CRect	SorRt;
	CString	str;
	BYTE	Type;
};

class CIsoMapToolDoc : public CDocument
{
protected: // create from serialization only
	CIsoMapToolDoc();
	DECLARE_DYNCREATE(CIsoMapToolDoc)

// Attributes
public:
	BOOL					m_TileLoad;
	BOOL					m_ObjLoad;	
	CImgDCFromFileForSpr	m_Tile_BMP;
	CImgDCFromFileForSpr	m_Obj_BMP;
	CString					m_Tile_FileName;
	CString					m_Obj_FileName;

	CPtrList				m_ObjList;
	CPtrList				m_ObjHeadList;
	
	int						m_TileSizeX;
	int						m_TileSizeY;
	int						m_MapSizeX;
	int						m_MapSizeY;
	int						m_MapCouserX;
	int						m_MapCouserY;

	BOOL					m_TileGuideView;
	BOOL					m_MapGuideView;
	BOOL					m_TIndexView;
	BOOL					m_MIndexView;
	
	BOOL					m_ChkAddObj;
	BOOL					m_ShowObj;
	
	BYTE					m_Radio_Flag;

	WORD					m_SelObj;

	BYTE					m_R;
	BYTE					m_G;
	BYTE					m_B;

	BYTE					m_Obj_R;
	BYTE					m_Obj_G;
	BYTE					m_Obj_B;

	BYTE					m_MapArr[MapArrMax_X][MapArrMax_Y];		//맵속성

	BOOL					m_MLine;	//테스트용 라인 체크
	
// Operations
public:	
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIsoMapToolDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CIsoMapToolDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CIsoMapToolDoc)
	afx_msg void OnFileNew();
	afx_msg void OnAddTile();
	afx_msg void OnAddObj();
	afx_msg void OnExportMap();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ISOMAPTOOLDOC_H__7042F816_7874_4056_859C_79262EEE99EC__INCLUDED_)
