#include "resource.h"
#include <Windows.h>

import Utility;

HINSTANCE g_hInstance { };                   // current instance
LPCWSTR szWindowClass { L"WindowClass" };    // the main window class name
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK TestDialogProc(HWND, UINT, WPARAM, LPARAM);
void OnBtnTestClick();

GDIUT::CSplitter g_Splitter;
GDIUT::CDynLayout g_DynLayout;
GDIUT::CLinkCtrl g_Link1;
GDIUT::CLinkCtrl g_Link2;
GDIUT::CMenu m_menu;

WPARAM RunMainWnd(HINSTANCE hInstance, int nCmdShow) {
	MyRegisterClass(hInstance);

	if (!InitInstance(hInstance, nCmdShow)) {
		return FALSE;
	}

	const auto hAccelTable = LoadAcceleratorsW(hInstance, MAKEINTRESOURCE(IDC_UTILITY));
	MSG msg;
	while (GetMessageW(&msg, nullptr, 0, 0)) {
		if (!TranslateAcceleratorW(msg.hwnd, hAccelTable, &msg)) {
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
	}

	return (int)msg.wParam;
}

int APIENTRY wWinMain(HINSTANCE hInstance, [[maybe_unused]] HINSTANCE hPrevInstance,
	[[maybe_unused]] LPWSTR lpCmdLine, [[maybe_unused]] int nCmdShow) {
	g_hInstance = hInstance;
	//RunMainWnd(g_hInstance, nCmdShow);
	DialogBoxParamW(g_hInstance, MAKEINTRESOURCE(IDD_TEST), nullptr, TestDialogProc, 0);

	return 0;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEXW wcex;
	wcex.cbSize = sizeof(WNDCLASSEX);
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_UTILITY));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_UTILITY);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	const auto hWnd = CreateWindowW(szWindowClass, L"Title", WS_OVERLAPPEDWINDOW,
	   CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);
	if (!hWnd) {
		return FALSE;
	}

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message) {
	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
		switch (wmId) { //Parse the menu selections:
		case IDM_ABOUT:
			DialogBoxParamW(g_hInstance, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About, 0);
			break;
		case IDM_EXIT:
			DestroyWindow(hWnd);
			break;
		default:
			return DefWindowProcW(hWnd, message, wParam, lParam);
		}
	}
	break;
	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		::BeginPaint(hWnd, &ps);
		::EndPaint(hWnd, &ps);
	}
	break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProcW(hWnd, message, wParam, lParam);
	}
	return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, [[maybe_unused]] LPARAM lParam)
{
	switch (message) {
	case WM_INITDIALOG:
		g_Link1.Initialize(hDlg, IDC_STATIC_COPYRIGHT, L"https://google.com");
		return (INT_PTR)TRUE;
	case WM_COMMAND:
		if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}
		break;
	}
	return (INT_PTR)FALSE;
}

auto CALLBACK TestDialogWMINITDIALOG(HWND hDlg)->INT_PTR {
	g_DynLayout.Initialize(hDlg);
	g_DynLayout.AddItem(IDC_BUTTON_TEST, GDIUT::CDynLayout::MoveNone(), GDIUT::CDynLayout::SizeHorzAndVert(50, 100));
	g_DynLayout.AddItem(IDC_LIST, GDIUT::CDynLayout::MoveHorz(50), GDIUT::CDynLayout::SizeHorzAndVert(50, 100));
	g_DynLayout.AddItem(IDOK, GDIUT::CDynLayout::MoveHorzAndVert(100, 100), GDIUT::CDynLayout::SizeNone());
	g_DynLayout.AddItem(IDCANCEL, GDIUT::CDynLayout::MoveHorzAndVert(100, 100), GDIUT::CDynLayout::SizeNone());
	g_DynLayout.Enable(true);

	g_Splitter.Initialize(hDlg, IDC_LIST, GDIUT::CSplitter::EAnchorSide::SIDE_LEFT, 10, IDC_SPLITTER_MAIN);
	GDIUT::CWnd wndMain { hDlg };
	g_Splitter.SetEdges(30, wndMain.GetClientRect().Width() - 30);
	g_Splitter.AddItem(IDC_BUTTON_TEST, true);

	g_Link1.Initialize(hDlg, IDC_STATIC1, L"https://google.com");
	g_Link2.Initialize(hDlg, IDC_STATIC2);

	m_menu.LoadMenuW(g_hInstance, IDR_COLORMENU);

	const auto flDPIScale = GDIUT::GetDPIScaleForHWND(hDlg);
	const auto iSizeIcon = static_cast<int>(16 * flDPIScale);
	const auto bmpSearch = static_cast<HBITMAP>(::LoadImageW(g_hInstance, MAKEINTRESOURCEW(IDB_SEARCH32),
		IMAGE_BITMAP, iSizeIcon, iSizeIcon, LR_CREATEDIBSECTION));
	const auto menuSub = m_menu.GetSubMenu(0);
	menuSub.SetItemBitmap(IDM_SEARCH, bmpSearch);

	const auto bmpMFC = static_cast<HBITMAP>(::LoadImageW(g_hInstance, MAKEINTRESOURCEW(IDB_MFC),
		IMAGE_BITMAP, iSizeIcon, iSizeIcon, LR_CREATEDIBSECTION));
	menuSub.SetItemBitmap(IDM_LONGMENU, bmpMFC);

	const auto icon32 = static_cast<HICON>(::LoadImageW(g_hInstance, MAKEINTRESOURCEW(IDI_UTILITY),
		IMAGE_ICON, iSizeIcon, iSizeIcon, 0));
	const auto bmpIcon = GDIUT::HBITMAPFromHICON(icon32);
	menuSub.SetItemBitmap(IDM_ICONMENU, bmpIcon);

	return (INT_PTR)TRUE;
}

INT_PTR CALLBACK TestDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
	switch (message) {
	case WM_COMMAND:
	{
		const auto uID = LOWORD(wParam); //Control ID or menu ID.

		if (uID == IDOK || uID == IDCANCEL) {
			::EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}

		if (uID == IDM_CHECKED) {
			const auto menuSub = m_menu.GetSubMenu(0);
			menuSub.SetItemCheck(IDM_CHECKED, !menuSub.IsItemChecked(IDM_CHECKED));
		}

		if (uID == IDC_BUTTON_TEST) {
			OnBtnTestClick();
		}
	}
	break;
	case WM_CONTEXTMENU:
	{
		POINT pt { .x { LOWORD(lParam) }, .y { HIWORD(lParam) } };
	//	GDIUT::MENUCOLORS mc { .clrBk = RGB(250, 0, 0) };
	//	menuClr.SetColors(mc);
		GDIUT::CMenuColor menuClr(m_menu.GetSubMenu(0));
		menuClr.TrackPopupMenu(pt.x, pt.y, hDlg);
	}
	break;
	case WM_DPICHANGED: {
		GDIUT::CWnd wndMain { hDlg };
		g_Splitter.SetEdges(30, wndMain.GetClientRect().Width() - 30);
		g_DynLayout.Enable(true);
		g_Link1.WMDPIChanged();
		g_Link2.WMDPIChanged();
		return 0;
	}
	case WM_GETDPISCALEDSIZE:
		g_DynLayout.Enable(false);
		return 0;
	case WM_INITDIALOG:
		return TestDialogWMINITDIALOG(hDlg);
	case WM_NOTIFY: {
		const auto pHDR = reinterpret_cast<NMHDR*>(lParam);
		if (pHDR->idFrom == IDC_SPLITTER_MAIN) {
			if (pHDR->code == GDIUT::CSplitter::SPLITTER_MSG_RESIZEEND) {
				g_DynLayout.Enable(true);
			}
		}
		return 0;
	}
	case WM_SIZE: {
		const auto wWidth = LOWORD(lParam);
		g_Splitter.SetEdges(30, wWidth - 30);
		break;
	}
	default:
		break;
	}

	return (INT_PTR)FALSE;
}

void OnBtnTestClick() {
	const COMDLG_FILTERSPEC arrFilter[] {
		{ .pszName { L"Template files (*.json)" }, .pszSpec { L"*.json" } },
		{ .pszName { L"All files (*.*)" }, .pszSpec { L"*.*" } }
	};

	const auto lmb = [](IFileOpenDialog* p, uintptr_t) { p->SetOkButtonLabel(L"Add Template"); };
	const GDIUT::OPENFILEDLG ofd { .spnFilter { arrFilter, 2 }, .pfnOnBeforeDlg { lmb } };
	(void)GDIUT::OpenFileDlg(ofd);
}

static_assert([] {
	constexpr RECT r { 0, 0, 10, 10 };
	constexpr GDIUT::CRect cr1(r);
	constexpr GDIUT::CRect cr2(nullptr);
	return r == cr1 && cr1.TopLeft() == GDIUT::CPoint { 0, 0 };
	}());

static_assert([] {
	//1. Default & parameterized construction.
	constexpr GDIUT::CPoint p0;
	static_assert(p0.x == 0 && p0.y == 0);

	constexpr GDIUT::CPoint p1(10, 20);
	static_assert(p1.x == 10 && p1.y == 20);

	//2. Converting construction from raw POINT.
	constexpr POINT raw { 30, 40 };
	constexpr GDIUT::CPoint p2(raw);
	static_assert(p2.x == 30 && p2.y == 40);

	//3. C++20 equality & synthesized != (both GDIUT::CPoint and raw POINT, both directions).
	static_assert(p1 == GDIUT::CPoint { 10, 20 });
	static_assert(p1 != p2);
	static_assert(p2 == raw);
	static_assert(raw == p2);
	static_assert(p1 != raw);
	static_assert(raw != p1);

	//4. Arithmetic operators (+ and -).
	constexpr GDIUT::CPoint sum = p1 + p2;
	static_assert(sum == GDIUT::CPoint { 40, 60 });

	constexpr GDIUT::CPoint diff = p2 - raw;
	static_assert(diff == GDIUT::CPoint { 0, 0 });

	//5. Mutating Offset methods.
	GDIUT::CPoint pMut = p1;
	pMut.Offset(5, -5);
	if (pMut != GDIUT::CPoint { 15, 15 }) { return false; }

	pMut.Offset(raw);
	if (pMut != GDIUT::CPoint { 45, 55 }) { return false; }

	//6. Pointer conversion operators (const and non-const).
	const POINT* pConstPtr = p1;
	LPPOINT pMutPtr = pMut;
	pMutPtr->x = 100;

	return pConstPtr->x == 10 && pMut.x == 100;
	}());

static_assert([] {
	GDIUT::CRect rc { RECT { .left { 10 } } };
	return std::is_trivially_copyable_v<GDIUT::CRect>;
	}());