#if !defined(AFX_OBJNAMEDLG_H__1047AABA_1D57_49B2_8C4F_56F8309B80DD__INCLUDED_)
#define AFX_OBJNAMEDLG_H__1047AABA_1D57_49B2_8C4F_56F8309B80DD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ObjNameDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CObjNameDlg dialog

class CObjNameDlg : public CDialog
{
// Construction
public:
	CObjNameDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CObjNameDlg)
	enum { IDD = IDD_DIALOG_NAME };
	CString	m_EditName;
	int		m_EditType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CObjNameDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CObjNameDlg)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OBJNAMEDLG_H__1047AABA_1D57_49B2_8C4F_56F8309B80DD__INCLUDED_)
