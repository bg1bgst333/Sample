// ヘッダファイルのインクルード
// 標準のヘッダファイル
#include <windows.h>	// 標準WindowsAPI
#include <tchar.h>		// TCHAR型
#include <commctrl.h>	// コモンコントロール

// 独自のヘッダファイル
#include "resource.h"	// リソースID


// 定数の定義
#define IDA_FILECOPY	165		// shell32.dllに含まれるファイルコピーのアニメーションのリソースID.(Animate_OpenExで使う.)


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
	wc.lpszClassName = _T("ANIMATE_CLASS");						// ウィンドウクラス名は"ANIMATE_CLASS".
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
		MessageBox(NULL, _T("RegisterClass failed!"), _T("ANIMATE_CLASS"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// ウィンドウの作成
	hWnd = CreateWindow(_T("ANIMATE_CLASS"), _T("ANIMATE_CLASS"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);	// CreateWindowで, 上で登録した"ANIMATE_CLASS"ウィンドウクラスのウィンドウを作成.
	if (hWnd == NULL) {	// ウィンドウの作成に失敗したとき.

		// エラー処理
		MessageBox(NULL, _T("CreateWindow failed!"), _T("ANIMATE_CLASS"), MB_OK | MB_ICONHAND);	// MessageBoxで"CreateWindow failed!"とエラーメッセージを表示.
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
				icex.dwICC = ICC_ANIMATE_CLASS;				// dwICCにICC_ANIMATE_CLASSを指定.(ANIMATE_CLASSはアニメーションコントロールのため, ICC_ANIMATE_CLASSで初期化する.)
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

// DialogProc関数の定義
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {	// ダイアログの処理をするコールバック関数.

	// ダイアログのメッセージ処理
	switch (uMsg) {	// uMsgの内容で判断.

		// ダイアログが初期化されたとき.
		case WM_INITDIALOG:	// ダイアログが初期化されたとき.(uMsgがWM_INITDIALOGの場合.)

			// WM_INITDIALOGブロック
			{

				// 変数の宣言
				HWND hWndAnim;		// アニメーションコントロールのウィンドウハンドルを格納するHWND型変数.

				// アニメーションコントロールのウィンドウハンドルを取得
				hWndAnim = GetDlgItem(hwndDlg, IDC_ANIMATE);	// GetDlgItemでIDC_ANIMATEのウィンドウハンドルを取得.

				// shell32.dllのファイルコピーのアニメーションを開く.(ACS_AUTOPLAYが指定されているので, 開いた時点で再生が始まる.)
				Animate_OpenEx(hWndAnim, GetModuleHandle(_T("shell32.dll")), MAKEINTRESOURCE(IDA_FILECOPY));	// Animate_OpenExでshell32.dllのIDA_FILECOPYを開く.

				// 開いた時点で自動再生が始まるので, 状態表示を"start"にする.
				SetDlgItemText(hwndDlg, IDC_STATIC_STATE, _T("state = start"));	// SetDlgItemTextでIDC_STATIC_STATEのテキストを"state = start"に変更.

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
				HWND hWndAnim;		// アニメーションコントロールのウィンドウハンドルを格納するHWND型変数.

				// アニメーションコントロールのウィンドウハンドルを取得
				hWndAnim = GetDlgItem(hwndDlg, IDC_ANIMATE);	// GetDlgItemでIDC_ANIMATEのウィンドウハンドルを取得.

				// ボタンが押されたときだけ処理する.
				if (HIWORD(wParam) == BN_CLICKED) {	// BN_CLICKEDの通知の場合.

					// どのボタンが押されたかで分岐する.
					switch (LOWORD(wParam)) {	// LOWORD(wParam)で押されたボタンのIDを判定する.

						// Playボタンのとき.
						case IDC_BUTTON_PLAY:	// IDC_BUTTON_PLAYの場合.

							// Animate_Playで, 最初から最後まで無限に再生する.(repの-1は無限回の意味.)
							Animate_Play(hWndAnim, 0, -1, -1);	// Animate_Playで再生を開始.
							SetDlgItemText(hwndDlg, IDC_STATIC_STATE, _T("state = start"));	// 状態表示を"state = start"に変更.

							// TRUEを返す.
							return TRUE;	// 処理したのでTRUE.

						// Stopボタンのとき.
						case IDC_BUTTON_STOP:	// IDC_BUTTON_STOPの場合.

							// Animate_Stopで再生を止める.
							Animate_Stop(hWndAnim);	// Animate_Stopで再生を停止.
							SetDlgItemText(hwndDlg, IDC_STATIC_STATE, _T("state = stop"));	// 状態表示を"state = stop"に変更.

							// TRUEを返す.
							return TRUE;	// 処理したのでTRUE.

						// 上記以外の場合.
						default:

							// 抜ける.
							break;	// breakで抜ける.

					}

				}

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

				// アニメーションが始まったとき.
				if (pNMHdr->idFrom == IDC_ANIMATE && pNMHdr->code == ACN_START) {	// IDC_ANIMATEからのACN_START通知の場合.

					// 状態の表示を更新する.
					SetDlgItemText(hwndDlg, IDC_STATIC_STATE, _T("state = start"));	// SetDlgItemTextでIDC_STATIC_STATEのテキストを"state = start"に変更.

				}

				// アニメーションが止まったとき.
				if (pNMHdr->idFrom == IDC_ANIMATE && pNMHdr->code == ACN_STOP) {	// IDC_ANIMATEからのACN_STOP通知の場合.

					// 状態の表示を更新する.
					SetDlgItemText(hwndDlg, IDC_STATIC_STATE, _T("state = stop"));	// SetDlgItemTextでIDC_STATIC_STATEのテキストを"state = stop"に変更.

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
