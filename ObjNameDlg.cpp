// ObjNameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "IsoMapTool.h"
#include "ObjNameDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CObjNameDlg dialog


CObjNameDlg::CObjNameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CObjNameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CObjNameDlg)
	m_EditName = _T("");
	m_EditType = 0;
	//}}AFX_DATA_INIT
}


void CObjNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CObjNameDlg)
	DDX_Text(pDX, IDC_EDIT_OBJ_NAME, m_EditName);
	DDX_Text(pDX, IDC_EDIT_TYPE, m_EditType);
	DDV_MinMaxInt(pDX, m_EditType, 0, 30000);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CObjNameDlg, CDialog)
	//{{AFX_MSG_MAP(CObjNameDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CObjNameDlg message handlers
