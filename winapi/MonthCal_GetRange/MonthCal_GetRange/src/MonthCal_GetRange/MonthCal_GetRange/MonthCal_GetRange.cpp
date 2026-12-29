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
void ShowRange(HWND hwndDlg);	// MonthCal_GetRangeの戻り値のフラグと範囲をIDC_STATIC_RANGEに表示する関数.

// _tWinMain関数の定義
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nShowCmd) {

	// 変数の宣言
	HWND hWnd;					// CreateWindowで作成したウィンドウのウィンドウハンドルを格納するHWND型変数hWnd.
	MSG msg;					// ウィンドウメッセージを格納するMSG構造体型変数msg.
	WNDCLASS wc;				// ウィンドウクラスを格納するWNDCLASS構造体型変数wc.

	// ウィンドウクラスの設定
	wc.lpszClassName = _T("MonthCal_GetRange");					// ウィンドウクラス名は"MonthCal_GetRange".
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
		MessageBox(NULL, _T("RegisterClass failed!"), _T("MonthCal_GetRange"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// ウィンドウの作成
	hWnd = CreateWindow(_T("MonthCal_GetRange"), _T("MonthCal_GetRange"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);	// CreateWindowで, 上で登録した"MonthCal_GetRange"ウィンドウクラスのウィンドウを作成.
	if (hWnd == NULL) {	// ウィンドウの作成に失敗したとき.

		// エラー処理
		MessageBox(NULL, _T("CreateWindow failed!"), _T("MonthCal_GetRange"), MB_OK | MB_ICONHAND);	// MessageBoxで"CreateWindow failed!"とエラーメッセージを表示.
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

// ShowRange関数の定義
void ShowRange(HWND hwndDlg) {	// MonthCal_GetRangeで範囲を取得し, 戻り値のフラグと範囲を表示する関数.

	// 変数の宣言
	HWND hWndMC;			// カレンダーコントロールのウィンドウハンドルを格納するHWND型変数.
	SYSTEMTIME rg[2];		// 範囲の最小と最大を格納するSYSTEMTIME構造体の配列.(rg[0]が最小, rg[1]が最大.)
	DWORD dwFlags;			// 設定されている範囲を示すフラグ.(GDTR_MINとGDTR_MAXのビット.)
	TCHAR tszMin[32];		// 最小の日付を表示用に組み立てるバッファ.
	TCHAR tszBuffer[128];	// 表示文字列を組み立てるバッファ.

	// カレンダーコントロールのウィンドウハンドルを取得
	hWndMC = GetDlgItem(hwndDlg, IDC_MONTHCAL);	// GetDlgItemでIDC_MONTHCALのウィンドウハンドルを取得.

	// 範囲を取得する.
	ZeroMemory(rg, sizeof(rg));				// ZeroMemoryでrgを0で初期化.
	dwFlags = MonthCal_GetRange(hWndMC, rg);	// MonthCal_GetRangeで範囲をrgに格納し, 戻り値のフラグを受け取る.

	// 範囲が設定されていないとき.
	if (dwFlags == 0) {	// フラグが0なら, 最小も最大も設定されていない.

		// "none"を表示する.
		SetDlgItemText(hwndDlg, IDC_STATIC_RANGE, _T("flags = 0 (range = none)"));	// SetDlgItemTextで"flags = 0 (range = none)"を表示.

	}
	// 範囲が一部でも設定されているとき.
	else {

		// 最小が設定されているときだけ日付を組み立てる.
		if (dwFlags & GDTR_MIN) {	// GDTR_MINのビットが立っていれば, 最小が設定されている.
			wsprintf(tszMin, _T("%04d-%02d-%02d"), rg[0].wYear, rg[0].wMonth, rg[0].wDay);	// wsprintfで最小の日付を組み立てる.
		}
		else {
			lstrcpy(tszMin, _T("-"));	// 最小が設定されていないときは"-"を表示.
		}

		// フラグの内容と最小の日付を表示文字列に組み立てて反映する.
		wsprintf(tszBuffer, _T("flags = %d (MIN:%s, MAX:%s)  min = %s"), dwFlags, (dwFlags & GDTR_MIN) ? _T("set") : _T("none"), (dwFlags & GDTR_MAX) ? _T("set") : _T("none"), tszMin);	// wsprintfで"flags = ..."の文字列を組み立てる.
		SetDlgItemText(hwndDlg, IDC_STATIC_RANGE, tszBuffer);	// SetDlgItemTextでIDC_STATIC_RANGEのテキストを更新.

	}

}

// DialogProc関数の定義
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ダイアログの処理をするコールバック関数.

	// ダイアログのメッセージ処理
	switch (uMsg) {	// uMsgの内容で判断.

		// ダイアログが初期化されたとき.
		case WM_INITDIALOG:	// ダイアログが初期化されたとき.(uMsgがWM_INITDIALOGの場合.)

			// WM_INITDIALOGブロック
			{

				// 初期状態の範囲を表示する.(まだ範囲は設定されていないので"none"になる.)
				ShowRange(hwndDlg);	// ShowRangeで初期の範囲を表示.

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

				// 変数の宣言
				HWND hWndMC;		// カレンダーコントロールのウィンドウハンドル.
				SYSTEMTIME rg[2];	// 設定する最小を格納するSYSTEMTIME構造体の配列.
				SYSTEMTIME st;		// 選択日を格納するSYSTEMTIME構造体型変数st.

				// ボタンが押されたときだけ処理する.
				if (LOWORD(wParam) == IDC_BUTTON_SET && HIWORD(wParam) == BN_CLICKED) {	// IDC_BUTTON_SETのBN_CLICKED通知の場合.

					// カレンダーコントロールのウィンドウハンドルを取得
					hWndMC = GetDlgItem(hwndDlg, IDC_MONTHCAL);	// GetDlgItemでIDC_MONTHCALのウィンドウハンドルを取得.

					// 最小だけ2026-07-01にする.(最大は設定しない.)
					ZeroMemory(rg, sizeof(rg));	// ZeroMemoryでrgを0で初期化.
					rg[0].wYear = 2026;	// 最小の年は2026.
					rg[0].wMonth = 7;	// 最小の月は7.
					rg[0].wDay = 1;		// 最小の日は1.

					// MonthCal_SetRangeで, 最小だけを設定する.(GDTR_MINのみ指定.)
					MonthCal_SetRange(hWndMC, GDTR_MIN, rg);	// GDTR_MINを指定して, 選べる範囲の最小を2026-07-01にする.

					// 選択日(2026-07-04)を入れて, 表示月を7月に移す.
					ZeroMemory(&st, sizeof(SYSTEMTIME));	// ZeroMemoryでstを0で初期化.
					st.wYear = 2026;	// 年は2026.
					st.wMonth = 7;		// 月は7.
					st.wDay = 4;		// 日は4.
					MonthCal_SetCurSel(hWndMC, &st);	// MonthCal_SetCurSelで選択日を2026-07-04にして, 表示月を7月に移す.

					// 設定後のフラグと範囲を表示する.
					ShowRange(hwndDlg);	// ShowRangeで, MonthCal_GetRangeから読み直したフラグと範囲を表示.

					// TRUEを返す.
					return TRUE;	// 処理したのでTRUE.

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
