#if !defined(AFX_COLOREDIT1_H__4DA7CBBC_BCA9_40AD_A61A_A7EE7F243C21__INCLUDED_)
#define AFX_COLOREDIT1_H__4DA7CBBC_BCA9_40AD_A61A_A7EE7F243C21__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColorEdit1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CColorEdit window

class CColorEdit : public CEdit
{
// Construction
public:
	CColorEdit();
	inline SetColor(BYTE r, BYTE g, BYTE b)
	{		
		m_R=r; m_G = g; m_B = b;		
	}
// Attributes
public:
	CBrush m_brush;
	BYTE m_R;
	BYTE m_G;
	BYTE m_B;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorEdit)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CColorEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CColorEdit)
		// NOTE - the ClassWizard will add and remove member functions here.
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLOREDIT1_H__4DA7CBBC_BCA9_40AD_A61A_A7EE7F243C21__INCLUDED_)
