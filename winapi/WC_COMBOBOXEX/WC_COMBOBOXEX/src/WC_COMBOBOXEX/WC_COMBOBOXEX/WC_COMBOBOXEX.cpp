// ヘッダファイルのインクルード
// 標準のヘッダファイル
#include <windows.h>	// 標準WindowsAPI
#include <tchar.h>		// TCHAR型
#include <commctrl.h>	// コモンコントロール

// 独自のヘッダファイル
#include "resource.h"	// リソースID

// グローバル変数の宣言
HIMAGELIST g_hImageList = NULL;	// コンボボックスエックスに設定するイメージリストのハンドル.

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
	wc.lpszClassName = _T("WC_COMBOBOXEX");						// ウィンドウクラス名は"WC_COMBOBOXEX".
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
		MessageBox(NULL, _T("RegisterClass failed!"), _T("WC_COMBOBOXEX"), MB_OK | MB_ICONHAND);	// MessageBoxで"RegisterClass failed!"とエラーメッセージを表示.
		return -1;	// 異常終了(1)

	}

	// ウィンドウの作成
	hWnd = CreateWindow(_T("WC_COMBOBOXEX"), _T("WC_COMBOBOXEX"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);	// CreateWindowで, 上で登録した"WC_COMBOBOXEX"ウィンドウクラスのウィンドウを作成.
	if (hWnd == NULL) {	// ウィンドウの作成に失敗したとき.

		// エラー処理
		MessageBox(NULL, _T("CreateWindow failed!"), _T("WC_COMBOBOXEX"), MB_OK | MB_ICONHAND);	// MessageBoxで"CreateWindow failed!"とエラーメッセージを表示.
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
				icex.dwICC = ICC_USEREX_CLASSES;				// dwICCにICC_USEREX_CLASSESを指定.(WC_COMBOBOXEXはコンボボックスエックスのため, ICC_USEREX_CLASSESで初期化する.)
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
				HWND hWndCBE;						// コンボボックスエックスのウィンドウハンドルを格納するHWND型変数.
				HICON hIcon;						// イメージリストに追加するアイコンのハンドル.
				COMBOBOXEXITEM cbei;				// 項目を追加するためのCOMBOBOXEXITEM構造体型変数.
				int i;								// ループカウンタ.
				LPCTSTR pszNames[4];				// 項目の表示文字列の配列.

				// 表示文字列の設定
				pszNames[0] = _T("Information");	// 項目0の表示文字列.
				pszNames[1] = _T("Warning");		// 項目1の表示文字列.
				pszNames[2] = _T("Error");			// 項目2の表示文字列.
				pszNames[3] = _T("Question");		// 項目3の表示文字列.

				// コンボボックスエックスのウィンドウハンドルを取得
				hWndCBE = GetDlgItem(hwndDlg, IDC_COMBOBOXEX);	// GetDlgItemでIDC_COMBOBOXEXのウィンドウハンドルを取得.

				// イメージリストの作成(16x16, 4個分)
				g_hImageList = ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 4, 0);	// ImageList_Createで16x16のイメージリストを作成.

				// アイコンをイメージリストに追加(16x16で読み込み)
				hIcon = (HICON)LoadImage(NULL, MAKEINTRESOURCE(IDI_INFORMATION), IMAGE_ICON, 16, 16, LR_SHARED);	// LoadImageで標準の情報アイコンを16x16で読み込む.
				ImageList_AddIcon(g_hImageList, hIcon);	// ImageList_AddIconでイメージリストに追加.
				hIcon = (HICON)LoadImage(NULL, MAKEINTRESOURCE(IDI_WARNING), IMAGE_ICON, 16, 16, LR_SHARED);		// 標準の警告アイコン.
				ImageList_AddIcon(g_hImageList, hIcon);	// イメージリストに追加.
				hIcon = (HICON)LoadImage(NULL, MAKEINTRESOURCE(IDI_ERROR), IMAGE_ICON, 16, 16, LR_SHARED);			// 標準のエラーアイコン.
				ImageList_AddIcon(g_hImageList, hIcon);	// イメージリストに追加.
				hIcon = (HICON)LoadImage(NULL, MAKEINTRESOURCE(IDI_QUESTION), IMAGE_ICON, 16, 16, LR_SHARED);		// 標準の質問アイコン.
				ImageList_AddIcon(g_hImageList, hIcon);	// イメージリストに追加.

				// コンボボックスエックスにイメージリストを設定
				SendMessage(hWndCBE, CBEM_SETIMAGELIST, 0, (LPARAM)g_hImageList);	// CBEM_SETIMAGELISTでイメージリストを設定.

				// 項目を追加
				for (i = 0; i < 4; i++) {	// 4つの項目を順に追加する.

					// COMBOBOXEXITEMの設定
					ZeroMemory(&cbei, sizeof(cbei));						// 構造体を0で初期化.
					cbei.mask = CBEIF_TEXT | CBEIF_IMAGE | CBEIF_SELECTEDIMAGE;	// 表示文字列・画像・選択時の画像を設定することを示す.
					cbei.iItem = i;											// 項目の位置.
					cbei.pszText = (LPTSTR)pszNames[i];						// 表示文字列.
					cbei.iImage = i;										// 通常時のイメージリストの番号.
					cbei.iSelectedImage = i;								// 選択時のイメージリストの番号.

					// 項目の追加
					SendMessage(hWndCBE, CBEM_INSERTITEM, 0, (LPARAM)&cbei);	// CBEM_INSERTITEMで項目を追加.

				}

				// 先頭の項目を選択
				SendMessage(hWndCBE, CB_SETCURSEL, 0, 0);	// CB_SETCURSELで0番目を選択状態にする.(表示される初期値.)

				// TRUEを返す.
				return TRUE;	// 成功できたのでTRUE.

			}

			// 抜ける.
			break;	// breakで抜ける.

		// ダイアログが破棄されたとき.
		case WM_DESTROY:	// ダイアログが破棄されたとき.(uMsgがWM_DESTROYの場合.)

			// WM_DESTROYブロック
			{

				// コンボボックスエックスからイメージリストを外してから破棄する.
				SendDlgItemMessage(hwndDlg, IDC_COMBOBOXEX, CBEM_SETIMAGELIST, 0, 0);	// 先にイメージリストの設定を外す.
				ImageList_Destroy(g_hImageList);	// ImageList_Destroyでイメージリストを破棄.
				g_hImageList = NULL;				// 破棄後はNULLに戻しておく.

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

		// コントロールから通知(WM_COMMAND)が送られてきたとき.
		case WM_COMMAND:	// コントロールから通知が送られてきたとき.(uMsgがWM_COMMANDの場合.)

			// WM_COMMANDブロック
			{

				// コンボボックスエックスの選択が変わったとき.
				if (LOWORD(wParam) == IDC_COMBOBOXEX && HIWORD(wParam) == CBN_SELCHANGE) {	// IDC_COMBOBOXEXからのCBN_SELCHANGE通知(選択が変わった)の場合.

					// 選択された項目を取得し, テキストへ反映する.
					{

						// このブロックのローカル変数.
						int iSel;						// 選択されている項目の番号.
						TCHAR tszText[64];				// 選択されている項目の表示文字列を格納するバッファ.
						TCHAR tszBuffer[128];			// 表示文字列を組み立てるバッファ.

						iSel = (int)SendDlgItemMessage(hwndDlg, IDC_COMBOBOXEX, CB_GETCURSEL, 0, 0);	// CB_GETCURSELで選択中の項目番号を取得.
						SendDlgItemMessage(hwndDlg, IDC_COMBOBOXEX, CB_GETLBTEXT, iSel, (LPARAM)tszText);	// CB_GETLBTEXTで選択中の項目の文字列を取得.
						wsprintf(tszBuffer, _T("item = %s (index = %d)"), tszText, iSel);	// wsprintfで表示文字列を組み立てる.
						SetDlgItemText(hwndDlg, IDC_STATIC_POS, tszBuffer);	// SetDlgItemTextでIDC_STATIC_POSのテキストを更新.(項目を選ぶたびに即座に反映される.)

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
