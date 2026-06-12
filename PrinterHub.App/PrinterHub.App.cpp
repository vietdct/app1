
// PrinterHub.App.cpp : Defines the class behaviors for the application.
//

#include "pch.h"
#include "framework.h"
#include "PrinterHub.App.h"
#include "PrinterHub.AppDlg.h"
#include "core/EventBus.h"
#include "Logic/Service/SnapshotService.h"
#include "ui/components/Menu/ExitAppCommand.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CPrinterHubAppApp

BEGIN_MESSAGE_MAP(CPrinterHubAppApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
	ON_THREAD_MESSAGE(WM_EVENT_BUS_SIGNAL , &CPrinterHubAppApp::OnEventBusSignal)
END_MESSAGE_MAP()


// CPrinterHubAppApp construction

CPrinterHubAppApp::CPrinterHubAppApp()
{
	// support Restart Manager
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

// The one and only CPrinterHubAppApp object

CPrinterHubAppApp theApp;


// CPrinterHubAppApp initialization

BOOL CPrinterHubAppApp::InitInstance()
{
	AfxOleInit();
	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();


	AfxEnableControlContainer();

	// Create the shell manager, in case the dialog contains
	// any shell tree view or shell list view controls.
	CShellManager *pShellManager = new CShellManager;

	// Activate "Windows Native" visual manager for enabling themes in MFC controls
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));
	
	//ON_MESSAGE(WM_EVENT_BUS_SIGNAL, &CPrinterHubAppDlg::OnEventBusSignal)
	EventBus::Get().SetupMainThread(::GetCurrentThreadId());
	CPrinterHubAppDlg dlg;
	m_pMainWnd = &dlg;
	const INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
		LOG_INFO("QUIT");
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
		LOG_INFO("QUIT_Cancel");
		
	}
	else if (nResponse == -1)
	{
		TRACE(traceAppMsg, 0, "Warning: dialog creation failed, so application is terminating unexpectedly.\n");
		TRACE(traceAppMsg, 0, "Warning: if you are using MFC controls on the dialog, you cannot #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
		LOG_INFO("QUIT - Dialog creation failed");
	}
	//PrinterHub::App::SnapshotService snapService;	
	//snapService.AutoSave(dlg.GetPrinterHubContext());

	// Delete the shell manager created above.
	if (pShellManager != nullptr)
	{
		delete pShellManager;
	}

#if !defined(_AFXDLL) && !defined(_AFX_NO_MFC_CONTROLS_IN_DIALOGS)
	ControlBarCleanUp();
#endif

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

void CPrinterHubAppApp::OnEventBusSignal(WPARAM wParam, LPARAM lParam)
{
	if (auto* data = reinterpret_cast<EventBus::PendingEvent*>(wParam)) {
		EventBus::Get().Dispatch(data->typeIdx, data->payload.get());
		delete data;
	}
}

