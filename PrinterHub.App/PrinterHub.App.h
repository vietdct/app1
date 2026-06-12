
// PrinterHub.App.h : main header file for the PROJECT_NAME application
//

#pragma once
#include "core/PrinterHubContext.h"
#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
#include <memory>

// CPrinterHubAppApp:
// See PrinterHub.App.cpp for the implementation of this class
//

class CPrinterHubAppApp : public CWinApp
{
public:
	CPrinterHubAppApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
protected:
	afx_msg void OnEventBusSignal(WPARAM wp, LPARAM lp);
	std::shared_ptr<PrinterHub::Core::PrinterHubContext> m_printerHubContext;
};

extern CPrinterHubAppApp theApp;
