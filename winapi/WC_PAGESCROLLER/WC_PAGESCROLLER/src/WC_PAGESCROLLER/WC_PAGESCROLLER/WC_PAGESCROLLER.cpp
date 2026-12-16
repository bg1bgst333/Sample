// ヘッダファイルのインクルード
// 標準のヘッダファイル
#include <windows.h>	// 標準WindowsAPI
#include <tchar.h>		// TCHAR型
#include <commctrl.h>	// コモンコントロール

// 独自のヘッダファイル
#include "resource.h"	// リソースID


// 定数の定義
#define WM_UPDATE_POS		(WM_APP + 1)	// スクロール後に位置表示を更新するためのユーザー定義メッセージ.(PGN_SCROLLの中でPostMessageで送る.)
#define CHILD_HEIGHT		600				// ページャーの子ウィンドウの高さ.(30行 x 20px.)
#define SCROLL_STEP			20				// 1回のスクロール量(px).


// 関数のプロトタイプ宣言
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);				// ウィンドウメッセージに対して独自の処理ができるように定義するコールバック関数WindowProc.
LRESULT CALLBACK PagerChildProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);			// ページャーの子ウィンドウのウィンドウプロシージャPagerChildProc.
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);				// ダイアログの処理をするコールバック関数DialogProc.

// _tWinMain関数の定義
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nShowCmd) {

	// 変数の宣言
	HWND hWnd;					// CreateWindowで作成したウィンドウのウィンドウハンドルを格納するHWND型変数hWnd.
	MSG msg;					// ウィンドウメッセージを格納するMSG構造体型変数msg.
	WNDCLASS wc;				// ウィンドウクラスを格納するWNDCLASS構造体型変数wc.
	WNDCLASS wcChild;			// ページャーの子ウィンドウのウィンドウクラスを格納するWNDCLASS構造体型変数wcChild.

	// ウィンドウクラスの設定
	wc.lpszClassName = _T("WC_PAGESCROLLER");					// ウィンドウクラス名は"WC_PAGESCROLLER".
	wc.style = CS_HREDRAW | CS_VREDRAW;							// スタイルはCS_HREDRAW | CS_VREDRAW.
	wc.lpfnWndProc = WindowProc;								// ウィンドウプロシージャは独自の処理を定義したWindowProc.
	wc.hInstance = hInstance;									// インスタンスハンドルは_tWinMainの引数.
	wc.hIcon = LoadIcon(hInstance, IDI_APPLICATION);			// アイコンはアプリケーション既定のもの.
	wc.hCursor = LoadCursor(hInstance, IDC_ARROW);				// カーソルは矢印.
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);		// 背景は白ブラシ.
	wc.lpszMenuName = MAKEINTRESOURCE(IDR_MAINMENU);			// メニューにはIDR_MAINMENUをMAKEINTRESOURCEマクロで指定.
	wc.cbClsExtra = 0;											// 0でよい.
	wc.cbWndExtra = 0;											// 0でよい.

	// ページャーの子ウィンドウのウィンドウクラスの設定
	wcChild.lpszClassName = _T("PAGER_CHILD_CLASS");			// 子ウィンドウのクラス名は"PAGER_CHILD_CLASS".
	wcChild.style = CS_HREDRAW | CS_VREDRAW;					// スタイルはCS_HREDRAW | CS_VREDRAW.
	wcChild.lpfnWndProc = PagerChildProc;						// ウィンドウプロシージャは子ウィンドウ用のPagerChildProc.
	wcChild.hInstance = hInstance;								// インスタンスハンドルは_tWinMainの引数.
	wcChild.hIcon = NULL;										// アイコンは不要.
	wcChild.hCursor = LoadCursor(hInstance, IDC_ARROW);			// カーソルは矢印.
	wcChild.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);	// 背景は白ブラシ.
	wcChild.lpszMenuName = NULL;								// メニューは不要.
	wcChild.cbClsExtra = 0;										// 0でよい.
	wcChild.cbWndExtra = 0;										// 0でよい.

	// ウィンドウクラスの登録
	if (!RegisterClass(&wc)) {	// RegisterClassでウィンドウクラスを登録し, 0が返ってきたらエラー.

		// エラー処理
		MessageBox(NULL, _T("RegisterClass failed!"), _T("WC_PAGESCROLLER"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// 子ウィンドウのウィンドウクラスの登録
	if (!RegisterClass(&wcChild)) {	// RegisterClassで子ウィンドウのウィンドウクラスを登録し, 0が返ってきたらエラー.

		// エラー処理
		MessageBox(NULL, _T("RegisterClass (child) failed!"), _T("WC_PAGESCROLLER"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass (child) failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// ウィンドウの作成
	hWnd = CreateWindow(_T("WC_PAGESCROLLER"), _T("WC_PAGESCROLLER"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);	// CreateWindowで, 上で登録した"WC_PAGESCROLLER"ウィンドウクラスのウィンドウを作成.
	if (hWnd == NULL) {	// ウィンドウの作成に失敗したとき.

		// エラー処理
		MessageBox(NULL, _T("CreateWindow failed!"), _T("WC_PAGESCROLLER"), MB_OK | MB_ICONHAND);	// MessageBoxで"CreateWindow failed!"とエラーメッセージを表示.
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
				icex.dwICC = ICC_PAGESCROLLER_CLASS;			// dwICCにICC_PAGESCROLLER_CLASSを指定.(WC_PAGESCROLLERはページャーコントロールのため, ICC_PAGESCROLLER_CLASSで初期化する.)
				InitCommonControlsEx(&icex);					// InitCommonControlsExでコモンコントロールを初期化.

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

// PagerChildProc関数の定義
LRESULT CALLBACK PagerChildProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ページャーの子ウィンドウのウィンドウプロシージャ.

	// ウィンドウメッセージに対する処理.
	switch (uMsg) {	// uMsgの内容で判断.

		// 再描画が必要なとき.
		case WM_PAINT:	// 再描画が必要なとき.(uMsgがWM_PAINTの場合.)

			// WM_PAINTブロック
			{

				// 変数の宣言
				PAINTSTRUCT ps;				// 描画情報を格納するPAINTSTRUCT構造体型変数ps.
				HDC hdc;					// 描画用のデバイスコンテキストハンドル.
				int i;						// ループカウンタ.
				TCHAR tszBuffer[32];		// 行の文字列を組み立てるバッファ.

				// 描画開始
				hdc = BeginPaint(hwnd, &ps);	// BeginPaintで描画を開始し, デバイスコンテキストハンドルを取得.

				// 30行分の文字列を描画する.(スクロールに応じて子ウィンドウごと移動するので, 行番号がページャーの位置に合わせて動いて見える.)
				for (i = 0; i < 30; i++) {	// 0から29まで繰り返す.

					// 行番号の文字列を組み立てる.
					wsprintf(tszBuffer, _T("line %02d"), i + 1);	// wsprintfで"line 01"などの文字列を組み立てる.

					// 行を描画する.
					TextOut(hdc, 10, i * 20 + 4, tszBuffer, lstrlen(tszBuffer));	// TextOutで1行分の文字列を描画.(各行は20pxずつ下にずらす.)

				}

				// 描画終了
				EndPaint(hwnd, &ps);	// EndPaintで描画を終了.

				// 処理済みなので0を返す.
				return 0;	// 処理したので戻り値として0を返す.

			}

			// 抜ける.
			break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

		// 上記以外の場合.
		default:

			// 既定の処理へ続ける.
			break;	// breakで抜けると, 既定の処理(DefWindowProc)へ続ける.

	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);

}

// DialogProc関数の定義
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ダイアログの処理をするコールバック関数.

	// ダイアログのメッセージ処理
	switch (uMsg) {	// uMsgの内容で判断.

		// ダイアログが初期化されたとき.
		case WM_INITDIALOG:	// ダイアログが初期化されたとき.(uMsgがWM_INITDIALOGの場合.)

			// WM_INITDIALOGブロック
			{

				// 変数の宣言
				HWND hWndPager;		// ページャーコントロールのウィンドウハンドルを格納するHWND型変数.
				HWND hWndChild;		// ページャーの子ウィンドウのウィンドウハンドルを格納するHWND型変数.

				// ページャーコントロールのウィンドウハンドルを取得
				hWndPager = GetDlgItem(hwndDlg, IDC_PAGER);	// GetDlgItemでIDC_PAGERのウィンドウハンドルを取得.

				// 子ウィンドウを作成.(親はページャーにする.)
				hWndChild = CreateWindow(_T("PAGER_CHILD_CLASS"), NULL, WS_CHILD | WS_VISIBLE, 0, 0, 180, CHILD_HEIGHT, hWndPager, NULL, GetModuleHandle(NULL), NULL);	// CreateWindowで子ウィンドウを作成.

				// ページャーに子ウィンドウを設定する.
				SendMessage(hWndPager, PGM_SETCHILD, 0, (LPARAM)hWndChild);	// PGM_SETCHILDで子ウィンドウをページャーに設定.(ページャーはこの子ウィンドウをスクロールする.)

				// サイズを再計算させる.
				SendMessage(hWndPager, PGM_RECALCSIZE, 0, 0);	// PGM_RECALCSIZEでページャーに子ウィンドウのサイズを再計算させる.(PGN_CALCSIZEが通知される.)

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

		// スクロール後の位置表示を更新するとき.
		case WM_UPDATE_POS:	// PGN_SCROLLの後にPostMessageで送られてくる.(uMsgがWM_UPDATE_POSの場合.)

			// WM_UPDATE_POSブロック
			{

				// 変数の宣言
				HWND hWndPager;			// ページャーコントロールのウィンドウハンドル.
				int iPos;				// 現在のスクロール位置.
				TCHAR tszBuffer[64];	// 表示文字列を組み立てるバッファ.

				// ページャーコントロールのウィンドウハンドルを取得
				hWndPager = GetDlgItem(hwndDlg, IDC_PAGER);	// GetDlgItemでIDC_PAGERのウィンドウハンドルを取得.

				// 現在のスクロール位置を取得.
				iPos = (int)SendMessage(hWndPager, PGM_GETPOS, 0, 0);	// PGM_GETPOSで現在のスクロール位置を取得.

				// 表示文字列を組み立てて反映する.
				wsprintf(tszBuffer, _T("position = %d"), iPos);	// wsprintfで"position = 数値"の文字列を組み立てる.
				SetDlgItemText(hwndDlg, IDC_STATIC_POS, tszBuffer);	// SetDlgItemTextでIDC_STATIC_POSのテキストを更新.

				// TRUEを返す.
				return TRUE;	// 処理できたのでTRUE.

			}

			// 抜ける.
			break;	// breakで抜ける.

		// コモンコントロールから通知が送られてきたとき.
		case WM_NOTIFY:	// コモンコントロールから通知が送られてきたとき.(uMsgがWM_NOTIFYの場合.)

			// WM_NOTIFYブロック
			{

				// 変数の宣言
				LPNMHDR pNMHdr;	// 通知の共通ヘッダを指すLPNMHDR型変数.

				// lParamをLPNMHDRにキャストして, どのコントロールの何の通知かを調べる.
				pNMHdr = (LPNMHDR)lParam;	// lParamをLPNMHDRにキャスト.

				// ページャーからの子ウィンドウのサイズ計算要求(PGN_CALCSIZE)の場合.
				if (pNMHdr->idFrom == IDC_PAGER && pNMHdr->code == PGN_CALCSIZE) {	// IDC_PAGERからのPGN_CALCSIZE通知の場合.

					// 変数の宣言
					LPNMPGCALCSIZE pCalc;	// 子ウィンドウのサイズ計算情報を指すLPNMPGCALCSIZE型変数.

					// lParamをLPNMPGCALCSIZEにキャスト.
					pCalc = (LPNMPGCALCSIZE)lParam;	// lParamをLPNMPGCALCSIZEにキャスト.

					// 高さの計算が要求されていれば, 子ウィンドウの全体の高さを設定する.
					if (pCalc->dwFlag & PGF_CALCHEIGHT) {	// dwFlagにPGF_CALCHEIGHTが立っていれば.

						// 子ウィンドウの高さを設定する.
						pCalc->iHeight = CHILD_HEIGHT;	// iHeightに子ウィンドウの高さ(600px)を設定.

					}

					// 処理したので戻り値として0を返す.
					return 0;	// 処理したので戻り値として0を返す.

				}

				// ページャーからのスクロール通知(PGN_SCROLL)の場合.
				if (pNMHdr->idFrom == IDC_PAGER && pNMHdr->code == PGN_SCROLL) {	// IDC_PAGERからのPGN_SCROLL通知の場合.

					// 変数の宣言
					LPNMPGSCROLL pScroll;	// スクロール情報を指すLPNMPGSCROLL型変数.

					// lParamをLPNMPGSCROLLにキャスト.
					pScroll = (LPNMPGSCROLL)lParam;	// lParamをLPNMPGSCROLLにキャスト.

					// 1回のスクロール量を設定する.
					pScroll->iScroll = SCROLL_STEP;	// iScrollに1回のスクロール量(20px)を設定.

					// スクロールが終わった後で位置を表示させる.(この通知の中ではまだ子ウィンドウが動いていないため, PostMessageで後から更新する.)
					PostMessage(hwndDlg, WM_UPDATE_POS, 0, 0);	// PostMessageでWM_UPDATE_POSを送る.

					// 処理したので戻り値として0を返す.
					return 0;	// 処理したので戻り値として0を返す.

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
