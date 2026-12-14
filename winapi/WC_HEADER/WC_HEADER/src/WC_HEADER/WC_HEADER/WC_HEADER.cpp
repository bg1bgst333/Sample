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

// _tWinMain関数の定義
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nShowCmd) {

	// 変数の宣言
	HWND hWnd;					// CreateWindowで作成したウィンドウのウィンドウハンドルを格納するHWND型変数hWnd.
	MSG msg;					// ウィンドウメッセージを格納するMSG構造体型変数msg.
	WNDCLASS wc;				// ウィンドウクラスを格納するWNDCLASS構造体型変数wc.

	// ウィンドウクラスの設定
	wc.lpszClassName = _T("WC_HEADER");						// ウィンドウクラス名は"WC_HEADER".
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
		MessageBox(NULL, _T("RegisterClass failed!"), _T("WC_HEADER"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// ウィンドウの作成
	hWnd = CreateWindow(_T("WC_HEADER"), _T("WC_HEADER"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);	// CreateWindowで, 上で登録した"WC_HEADER"ウィンドウクラスのウィンドウを作成.
	if (hWnd == NULL) {	// ウィンドウの作成に失敗したとき.

		// エラー処理
		MessageBox(NULL, _T("CreateWindow failed!"), _T("WC_HEADER"), MB_OK | MB_ICONHAND);	// MessageBoxで"CreateWindow failed!"とエラーメッセージを表示.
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
				icex.dwICC = ICC_LISTVIEW_CLASSES;				// dwICCにICC_LISTVIEW_CLASSESを指定.(WC_HEADERはヘッダーコントロールのため, ICC_LISTVIEW_CLASSESで初期化する.)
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

// DialogProc関数の定義
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ダイアログの処理をするコールバック関数.

	// ダイアログのメッセージ処理
	switch (uMsg) {	// uMsgの内容で判断.

		// ダイアログが初期化されたとき.
		case WM_INITDIALOG:	// ダイアログが初期化されたとき.(uMsgがWM_INITDIALOGの場合.)

			// WM_INITDIALOGブロック
			{

				// 変数の宣言
				HWND hWndHD;		// ヘッダーコントロールのウィンドウハンドルを格納するHWND型変数.
				HDITEM hdi;			// 列を追加するためのHDITEM構造体型変数.
				int i;				// ループカウンタ.
				LPTSTR pszNames[3];	// 列の見出し文字列の配列.
				int cxWidths[3];	// 各列の幅の配列.

				// 列の見出しと幅の設定
				pszNames[0] = _T("Name");		// 列0の見出し.
				pszNames[1] = _T("Size");		// 列1の見出し.
				pszNames[2] = _T("Date");		// 列2の見出し.
				cxWidths[0] = 80;				// 列0の幅.
				cxWidths[1] = 60;				// 列1の幅.
				cxWidths[2] = 60;				// 列2の幅.

				// ヘッダーコントロールのウィンドウハンドルを取得
				hWndHD = GetDlgItem(hwndDlg, IDC_HEADER);	// GetDlgItemでIDC_HEADERのウィンドウハンドルを取得.

				// 列を追加
				for (i = 0; i < 3; i++) {	// 3つの列を順に追加する.

					// HDITEMの設定
					ZeroMemory(&hdi, sizeof(hdi));			// 構造体を0で初期化.
					hdi.mask = HDI_TEXT | HDI_WIDTH;		// 見出し文字列と幅を設定することを示す.
					hdi.pszText = pszNames[i];				// 見出し文字列.
					hdi.cxy = cxWidths[i];					// 列の幅.
					hdi.cchTextMax = 0;						// 見出しを書き込むことはないので0でよい.

					// 列の追加
					SendMessage(hWndHD, HDM_INSERTITEM, (WPARAM)i, (LPARAM)&hdi);	// HDM_INSERTITEMで列を末尾に追加.

				}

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

		// コモンコントロールから通知が送られてきたとき.
		case WM_NOTIFY:	// コモンコントロールから通知が送られてきたとき.(uMsgがWM_NOTIFYの場合.)

			// WM_NOTIFYブロック
			{

				// 変数の宣言
				LPNMHDR pNMHdr;	// 通知の共通ヘッダを指すLPNMHDR型変数.

				// lParamをLPNMHDRにキャストして, どのコントロールの何の通知かを調べる.
				pNMHdr = (LPNMHDR)lParam;	// lParamをLPNMHDRにキャスト.

				if (pNMHdr->idFrom == IDC_HEADER && pNMHdr->code == HDN_ITEMCLICK) {	// IDC_HEADERからのHDN_ITEMCLICK通知(見出しがクリックされた)の場合.

					// クリックされた列の見出しを取得し, テキストへ反映する.
					{

						// このブロックのローカル変数.
						LPNMHEADER pHeader;		// HDN_ITEMCLICK通知固有の情報(クリックされた列の番号など)を指すLPNMHEADER型変数.
						HDITEM hdi;				// 列の情報を受け取るHDITEM構造体型変数.
						TCHAR tszText[64];		// 見出し文字列を受け取るバッファ.
						TCHAR tszBuffer[128];	// 表示文字列を組み立てるバッファ.

						pHeader = (LPNMHEADER)lParam;	// lParamをLPNMHEADERにキャストし直す.(先頭のNMHDR部分は共通なので, 同じlParamをより詳しい構造体として読み直せる.)

						// クリックされた列の見出しを取得
						ZeroMemory(&hdi, sizeof(hdi));		// 構造体を0で初期化.
						hdi.mask = HDI_TEXT;				// 見出し文字列を取得することを示す.
						hdi.pszText = tszText;				// 取得先のバッファ.
						hdi.cchTextMax = 64;				// バッファの文字数.
						SendMessage(pNMHdr->hwndFrom, HDM_GETITEM, (WPARAM)pHeader->iItem, (LPARAM)&hdi);	// HDM_GETITEMで列の見出しを取得.

						wsprintf(tszBuffer, _T("column = %s (index = %d)"), tszText, pHeader->iItem);	// wsprintfで表示文字列を組み立てる.
						SetDlgItemText(hwndDlg, IDC_STATIC_POS, tszBuffer);	// SetDlgItemTextでIDC_STATIC_POSのテキストを更新.(見出しをクリックするたびに即座に反映される.)

					}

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
