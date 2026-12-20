// ヘッダファイルのインクルード
// 標準のヘッダファイル
#include <windows.h>	// 標準WindowsAPI
#include <tchar.h>		// TCHAR型
#include <commctrl.h>	// コモンコントロール

// 独自のヘッダファイル
#include "resource.h"	// リソースID


// 関数のプロトタイプ宣言
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);	// ウィンドウメッセージに対して独自の処理ができるように定義するコールバック関数WindowProc.
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);	// ダイアログの処理をするコールバック関数DialogProc.
#define IDT_HIT 1		// Hitボタン押下から判定までのタイマーID.

void ShowHit(HWND hwndDlg);	// MonthCal_HitTestでマウスカーソル位置を判定し, IDC_STATIC_HITに表示する関数.

// _tWinMain関数の定義
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nShowCmd) {

	// 変数の宣言
	HWND hWnd;					// CreateWindowで作成したウィンドウのウィンドウハンドルを格納するHWND型変数hWnd.
	MSG msg;					// ウィンドウメッセージを格納するMSG構造体型変数msg.
	WNDCLASS wc;				// ウィンドウクラスを格納するWNDCLASS構造体型変数wc.

	// ウィンドウクラスの設定
	wc.lpszClassName = _T("MonthCal_HitTest");					// ウィンドウクラス名は"MonthCal_HitTest".
	wc.style = CS_HREDRAW | CS_VREDRAW;							// スタイルはCS_HREDRAW | CS_VREDRAW.
	wc.lpfnWndProc = WindowProc;								// ウィンドウプロシージャは独自の処理を定義したWindowProc.
	wc.hInstance = hInstance;									// インスタンスハンドルは_tWinMainの引数.
	wc.hIcon = LoadIcon(hInstance, IDI_APPLICATION);			// アイコンはアプリケーション既定のもの.
	wc.hCursor = LoadCursor(hInstance, IDC_ARROW);				// カーソルは矢印.
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);		// 背景は白ブラシ.
	wc.lpszMenuName = MAKEINTRESOURCE(IDR_MAINMENU);			// メニューにはIDR_MAINMENUをMAKEINTRESOURCEマクロで指定.
	wc.cbClsExtra = 0;											// 0でよい.
	wc.cbWndExtra = 0;											// 0でよい.

	// ウィンドウクラスの登録
	if (!RegisterClass(&wc)) {	// RegisterClassでウィンドウクラスを登録し, 0が返ってきたらエラー.

		// エラー処理
		MessageBox(NULL, _T("RegisterClass failed!"), _T("MonthCal_HitTest"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// ウィンドウの作成
	hWnd = CreateWindow(_T("MonthCal_HitTest"), _T("MonthCal_HitTest"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);	// CreateWindowで, 上で登録した"MonthCal_HitTest"ウィンドウクラスのウィンドウを作成.
	if (hWnd == NULL) {	// ウィンドウの作成に失敗したとき.

		// エラー処理
		MessageBox(NULL, _T("CreateWindow failed!"), _T("MonthCal_HitTest"), MB_OK | MB_ICONHAND);	// MessageBoxで"CreateWindow failed!"とエラーメッセージを表示.
		return -2;	// 異常終了(2)

	}

	// ウィンドウの表示
	ShowWindow(hWnd, SW_SHOW);	// ShowWindowにSW_SHOWを指定してウィンドウの表示.

	// メッセージループ
	while (GetMessage(&msg, NULL, 0, 0) > 0) {	// GetMessageでメッセージを取得し, 戻り値が0より大きい間はループを続ける.

		// ウィンドウメッセージの送出
		DispatchMessage(&msg);	// DispatchMessageで受け取ったメッセージをウィンドウプロシージャ(今回は独自に定義するWindowProc)に送出.
		TranslateMessage(&msg);	// TranslateMessageで仮想キーメッセージを文字メッセージへ変換.

	}

	// プログラムの終了
	return (int)msg.wParam;	// 終了コード(msg.wParam)を戻り値として返す.

}

// WindowProc関数の定義
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ウィンドウメッセージに対して独自の処理ができるように定義するウィンドウプロシージャ.

	// ウィンドウメッセージに対する処理.
	switch (uMsg) {	// switch-case文でuMsgの値ごとに処理を振り分ける.

		// ウィンドウの作成が開始されたとき.
		case WM_CREATE:		// ウィンドウの作成が開始されたとき.(uMsgがWM_CREATEの場合.)

			// WM_CREATEブロック
			{

				// 変数の宣言
				INITCOMMONCONTROLSEX icex;	// 初期化するコモンコントロールの種類を指定するINITCOMMONCONTROLSEX構造体型変数.

				// コモンコントロールの初期化
				icex.dwSize = sizeof(INITCOMMONCONTROLSEX);	// dwSizeは構造体自身のサイズ.
				icex.dwICC = ICC_DATE_CLASSES;				// dwICCにICC_DATE_CLASSESを指定.(MONTHCAL_CLASSは日付系のコントロールのため, ICC_DATE_CLASSESで初期化する.)
				InitCommonControlsEx(&icex);				// InitCommonControlsExでコモンコントロールを初期化.

				// ウィンドウ作成続行
				return 0;	// returnして0を返すと, ウィンドウ作成を続けるとする.

			}

			// 既定の処理へ続ける.
			break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

		// ウィンドウが破棄されたとき.
		case WM_DESTROY:	// ウィンドウが破棄されたとき.(uMsgがWM_DESTROYの場合.)

			// WM_DESTROYブロック
			{

				// メッセージループを抜ける.
				PostQuitMessage(0);	// PostQuitMessageで終了コードを0とするWM_QUITメッセージを送信.

			}

			// 既定の処理へ続ける.
			break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

		// メニュー項目が選択されたり, ボタンなどのコントロールが押されたりしたとき.
		case WM_COMMAND:	// メニュー項目が選択されたり, ボタンなどのコントロールが押されたりしたとき.(uMsgがWM_COMMANDの場合.)

			// WM_COMMANDブロック
			{

				// どのメニュー項目が選択されたかを判定する.
				switch (LOWORD(wParam)) {	// LOWORD(wParam)で選択されたメニュー項目のIDが取得できるので, その値で判定する.

					// 取得したIDごとに処理を分岐.
					// Dialogが選択されたとき.
					case ID_DIALOG:

						// ID_DIALOGブロック
						{

							// 変数の宣言
							HINSTANCE hInstance;	// アプリケーションインスタンスハンドル

							// hInstanceを取得
							hInstance = (HINSTANCE)GetWindowLong(hwnd, GWL_HINSTANCE);	// GetWindowLongでアプリケーションインスタンスハンドルを取得し, hInstanceに格納.

							// ダイアログボックスの表示
							DialogBox(hInstance, MAKEINTRESOURCEW(IDD_DIALOG1), hwnd, DialogProc);	// DialogBoxでダイアログボックスを表示.(ダイアログの処理はDialogProcに書いてある.)

							// 0を返す.
							return 0;	// 処理したので戻り値として0を返す.

						}

						// 既定の処理へ続ける.
						break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

						// 上記以外の場合.
					default:

						// 既定の処理へ続ける.
						break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

				}

			}

		// 上記以外の場合.
		default:

			// 既定の処理へ続ける.
			break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);

}

// ShowHit関数の定義
void ShowHit(HWND hwndDlg) {	// マウスカーソルの位置をMonthCal_HitTestで判定して表示する関数.

	// 変数の宣言
	HWND hWndMC;			// カレンダーコントロールのウィンドウハンドルを格納するHWND型変数.
	POINT pt;				// マウスカーソルの位置を格納するPOINT構造体型変数pt.
	MCHITTESTINFO mchti;	// MonthCal_HitTestで使うMCHITTESTINFO構造体型変数mchti.
	LPCTSTR tszKind;		// 判定結果の種類を指す文字列.
	TCHAR tszBuffer[128];	// 表示文字列を組み立てるバッファ.

	// カレンダーコントロールのウィンドウハンドルを取得
	hWndMC = GetDlgItem(hwndDlg, IDC_MONTHCAL);	// GetDlgItemでIDC_MONTHCALのウィンドウハンドルを取得.

	// マウスカーソルの位置を, カレンダーコントロールのクライアント座標に変換する.
	GetCursorPos(&pt);				// GetCursorPosでマウスカーソルの位置(画面座標)をptに格納.
	ScreenToClient(hWndMC, &pt);	// ScreenToClientで画面座標をクライアント座標に変換.

	// 判定する.
	ZeroMemory(&mchti, sizeof(mchti));		// mchtiを0で初期化.
	mchti.cbSize = sizeof(mchti);			// cbSizeに構造体のサイズを設定.
	mchti.pt = pt;							// 判定する位置をptに設定.
	MonthCal_HitTest(hWndMC, &mchti);	// MonthCal_HitTestでuHitとstに判定結果が入る.

	// 判定結果の種類を決める.
	if (mchti.uHit == MCHT_NOWHERE) {
		tszKind = _T("nowhere");
	} else if (mchti.uHit == MCHT_CALENDARDATE) {
		tszKind = _T("calendar date");
	} else if (mchti.uHit == MCHT_CALENDARDATENEXT) {
		tszKind = _T("date (next month)");
	} else if (mchti.uHit == MCHT_CALENDARDATEPREV) {
		tszKind = _T("date (prev month)");
	} else if (mchti.uHit == MCHT_TITLEBTNNEXT) {
		tszKind = _T("next button");
	} else if (mchti.uHit == MCHT_TITLEBTNPREV) {
		tszKind = _T("prev button");
	} else if (mchti.uHit == MCHT_TODAYLINK) {
		tszKind = _T("today link");
	} else if ((mchti.uHit & 0x000F0000) == MCHT_TITLE) {
		tszKind = _T("title");
	} else if ((mchti.uHit & 0x000F0000) == MCHT_CALENDAR) {
		tszKind = _T("calendar");
	} else {
		tszKind = _T("other");
	}

	// 日付の上なら日付も表示する.
	if (mchti.uHit == MCHT_CALENDARDATE || mchti.uHit == MCHT_CALENDARDATENEXT || mchti.uHit == MCHT_CALENDARDATEPREV) {
		wsprintf(tszBuffer, _T("hit = %s %04d-%02d-%02d"), tszKind, mchti.st.wYear, mchti.st.wMonth, mchti.st.wDay);	// 種類と日付を組み立てる.
	} else {
		wsprintf(tszBuffer, _T("hit = %s"), tszKind);	// 種類を組み立てる.
	}
	SetDlgItemText(hwndDlg, IDC_STATIC_HIT, tszBuffer);	// SetDlgItemTextでIDC_STATIC_HITのテキストを更新.

}

// DialogProc関数の定義
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ダイアログの処理をするコールバック関数.

	// ダイアログのメッセージ処理
	switch (uMsg) {	// uMsgの内容で判断.

		// ダイアログが初期化されたとき.
		case WM_INITDIALOG:	// ダイアログが初期化されたとき.(uMsgがWM_INITDIALOGの場合.)

			// WM_INITDIALOGブロック
			{

				// 初期状態の今日の日付を表示する.
				SetDlgItemText(hwndDlg, IDC_STATIC_HIT, _T("hit = press Hit, then move the cursor within 3 s"));	// 初期の案内を表示.

				// TRUEを返す.
				return TRUE;	// 成功できたのでTRUE.

			}

			// 抜ける.
			break;	// breakで抜ける.

		// ダイアログが閉じられたとき.
		case WM_CLOSE:	// ダイアログが閉じられたとき.(uMsgがWM_CLOSEの場合.)

			// WM_CLOSEブロック
			{

				// ダイアログを終了させる.
				EndDialog(hwndDlg, IDOK);	// EndDialogでダイアログを終了させる.

				// TRUEを返す.
				return TRUE;	// 処理できたのでTRUE.

			}

			// 抜ける.
			break;	// breakで抜ける.

		// ボタンが押されたとき.
		case WM_COMMAND:	// ボタンなどのコントロールが押されたとき.(uMsgがWM_COMMANDの場合.)

			// WM_COMMANDブロック
			{

				// ボタンが押されたときだけ処理する.
				if (LOWORD(wParam) == IDC_BUTTON_HIT && HIWORD(wParam) == BN_CLICKED) {	// IDC_BUTTON_HITのBN_CLICKED通知の場合.



					// 判定の準備をする(3秒後に判定する).
					SetDlgItemText(hwndDlg, IDC_STATIC_HIT, _T("hit = waiting 3 s..."));	// 案内を表示.
					SetTimer(hwndDlg, IDT_HIT, 3000, NULL);	// SetTimerで3秒後にWM_TIMERを送る.

					// TRUEを返す.
					return TRUE;	// 処理したのでTRUE.

				}

			}

			// 抜ける.
			break;	// breakで抜ける.

		// タイマーが発生したとき.
		case WM_TIMER:	// タイマーが発生したとき.(uMsgがWM_TIMERの場合.)

			// WM_TIMERブロック
			{

				// 判定用のタイマーだけ処理する.
				if (wParam == IDT_HIT) {
					KillTimer(hwndDlg, IDT_HIT);	// KillTimerで1回だけで止める.
					ShowHit(hwndDlg);				// ShowHitで, 今のマウスカーソルの位置を判定して表示.
					return TRUE;					// 処理したのでTRUE.
				}

			}

			// 抜ける.
			break;	// breakで抜ける.

		// 上記以外の場合.
		default:

			// 抜ける.
			break;	// breakで抜ける.

	}

	// ここに来たときは処理できていない.
	return FALSE;	// 処理できていないのでFALSE.

}
