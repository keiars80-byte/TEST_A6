

#ifndef _MC8000P_DLL_H_
#define _MC8000P_DLL_H_

//#ifdef MC8000P_DLL_EXPORTS
//#define MC8000P_DLL_API __declspec(dllexport)
//#else
//#define MC8000P_DLL_API __declspec(dllimport)
//#endif

#define MC8000P_DLL_API

#include <vcl.h>

#ifdef __cplusplus
extern "C" {


///////////////////////////////////////////////////////////////////////////
//
//							定?
//
///////////////////////////////////////////////////////////////////////////

// レジス?番号
#define MCX_WR0		0x0000		// WR0
#define MCX_WR1		0x0001		// WR1
#define MCX_WR2		0x0002		// WR2
#define MCX_WR3		0x0003		// WR3
#define MCX_WR4		0x0004		// WR4
#define MCX_WR5		0x0005		// WR5
#define MCX_WR6		0x0006		// WR6
#define MCX_WR7		0x0007		// WR7

#define MCX_RR0		0x0000		// RR0
#define MCX_RR1		0x0001		// RR1
#define MCX_RR2		0x0002		// RR2
#define MCX_RR3		0x0003		// RR3
#define MCX_RR4		0x0004		// RR4
#define MCX_RR5		0x0005		// RR5
#define MCX_RR6		0x0006		// RR6
#define MCX_RR7		0x0007		// RR7

// 軸定?
#define AXIS_ALL	0xF			// 全軸
#define AXIS_X		0x1			// Ｘ軸
#define AXIS_Y		0x2			// Ｙ軸
#define AXIS_Z		0x4			// Ｚ軸
#define AXIS_U		0x8			// Ｕ軸
#define AXIS_NONE	0			// 軸指定無し

// デバイスＩＤ
#define ID_MC8043P	0xA0A2		// MC8043P
#define ID_MC8080P	0xA07D		// MC8080P
#define ID_MC8082P	0xA0D0		// MC8082P

//-------------------------------------------
//				コ?ンド定?
//-------------------------------------------
// ドライブ命令
#define CMD_F_DRV_P				0x20	// ?方向定量パルスドライブ
#define CMD_F_DRV_M				0x21	// ?方向定量パルスドライブ
#define CMD_C_DRV_P				0x22	// ?方向連続パルスドライブ
#define CMD_C_DRV_M				0x23	// ?方向連続パルスドライブ
#define CMD_START_HOLD			0x24	// ドライブ開始ホ?ルド
#define CMD_START_FREE			0x25	// ドライブ開始フリ??終了ステ??スクリア
#define CMD_STP_STS_CLR			0x25	// ドライブ開始フリ??終了ステ??スクリア
#define CMD_STOP_DEC			0x26	// ドライブ減速停?
#define CMD_STOP_SUDDEN			0x27	// ドライブ即停?

// 補間命令		※MCX314As 専用
#define CMD_IP_2ST				0x30	// ２軸直線補間ドライブ
#define CMD_IP_3ST				0x31	// ３軸直線補間ドライブ
#define CMD_IP_CW				0x32	// ＣＷ?弧補間ドライブ
#define CMD_IP_CCW				0x33	// ＣＣＷ?弧補間ドライブ
#define CMD_IP_2BP				0x34	// ２軸ビットパ??ン補間ドライブ
#define CMD_IP_3BP				0x35	// ３軸ビットパ??ン補間ドライブ
#define CMD_BP_ENABLED			0x36	// ＢＰレジス?書き込み可
#define CMD_BP_DISABLED			0x37	// ＢＰレジス?書き込み不可
#define CMD_BP_STACK			0x38	// ＢＰデ??ス?ック
#define CMD_BP_CLR				0x39	// ＢＰデ??クリア
#define CMD_IP_1STEP			0x3A	// 補間シングルステップ
#define CMD_IP_DEC_VALID		0x3B	// 減速有効
#define CMD_IP_DEC_INVALID		0x3C	// 減速無効
#define CMD_IP_INTRPT_CLR		0x3D	// 補間割り込みクリア

// その他の命令
#define CMD_HOME_EXEC			0x62	// 自動原?出し実行
#define CMD_DEVCTR_CLR			0x63	// 偏差カウン?クリアパルス出力
#define CMD_SYNC_ACTIVE			0x65	// 同期動作起動    ※MCX314As 専用
#define CMD_NOP					0x0F	// ＮＯＰ（軸切り換え用）

//-------------------------------------------------------------
//		補間終了メッセ?ジ、終了ステ??ス	※MCX314As 専用
//-------------------------------------------------------------

// 補間終了メッセ?ジ
#define WM_BP_END			(WM_USER + 1)	// ＢＰ補間終了メッセ?ジ
#define WM_CIP_END			(WM_USER + 2)	// 連続補間終了メッセ?ジ

//***** BP補間?終了ステ??ス *****
// ■正常
#define BP_START			0x101		// バックグラウンドでBP補間を開始した
#define BP_END				0x102		// BP補間正常終了

// ■補間開始前のエラ?
#define BP_CNT_ERR			0x111		// 指定されたデ??数が範囲外
#define BP_ALREADY_EXEC		0x112		// 既にＢＰ補間、あるいは連続補間が実行中
#define BP_THREAD_ERR		0x113		// スレッドを起動できなかった
#define BP_MALLOC_ERR		0x114		// メモリを確保できなかった
#define BP_PARAM_ERR		0x116		// 引数の値が正しくない
#define BP_NOT_OPEN_ERR		0x117		// 指定した??ドがオ?プンされていない
#define BP_OTHER_ERR		0x118		// その他のエラ?

// ■補間実行中のエラ?
#define BP_STOP				0x121		// BP補間が途中で停?した（速度が速く次デ??のス?ックが間に合わなかった場合）
#define BP_USER_STOP		0x122		// BP補間実行中にユ?ザ?が中断した
#define BP_DRIVE_ERR		0x123		// BP補間実行中に??ドでエラ?発生（RR0にエラ?情報がセットされた）

//***** 連続補間?終了ステ??ス *****
// ■正常
#define CIP_START			0x201		// バックグラウンドで連続補間を開始した
#define CIP_END				0x202		// 連続補間正常終了

// ■補間開始前のエラ?
#define CIP_CNT_ERR			0x211		// 指定されたデ??数が範囲外
#define CIP_ALREADY_EXEC	0x212		// 既にＢＰ補間、あるいは連続補間が実行中
#define CIP_THREAD_ERR		0x213		// スレッドを起動できなかった
#define CIP_MALLOC_ERR		0x214		// メモリを確保できなかった
#define CIP_CMD_ERR			0x215		// コ?ンドエラ?（ユ?ザ?が指定したコ?ンドが間違っている）
#define CIP_PARAM_ERR		0x216		// 引数の値が正しくない
#define CIP_NOT_OPEN_ERR	0x217		// 指定した??ドがオ?プンされていない
#define CIP_OTHER_ERR		0x218		// その他のエラ?

// ■補間実行中のエラ?
#define CIP_STOP			0x221		// 連続補間が途中で停?した（速度が速く次デ??のセットが間に合わなかった場合）
#define CIP_USER_STOP		0x222		// 連続補間実行中にユ?ザ?が中断した
#define CIP_DRIVE_ERR		0x223		// 連続補間実行中に??ドでエラ?発生（RR0にエラ?情報がセットされた）

//-------------------------------------------------------------
//			補間デ??の?造体	※MCX314As 専用
//-------------------------------------------------------------
#pragma pack(push,8)

// ２軸ＢＰ補間
typedef struct _DATA_2BP
{
	USHORT Bp1p;		// BP1Pデ??
	USHORT Bp1m;		// BP1Mデ??
	USHORT Bp2p;		// BP2Pデ??
	USHORT Bp2m;		// BP2Mデ??
} DATA_2BP;

// ３軸ＢＰ補間
typedef struct _DATA_3BP
{
	USHORT Bp1p;		// BP1Pデ??
	USHORT Bp1m;		// BP1Mデ??
	USHORT Bp2p;		// BP2Pデ??
	USHORT Bp2m;		// BP2Mデ??
	USHORT Bp3p;		// BP3Pデ??
	USHORT Bp3m;		// BP3Mデ??
} DATA_3BP;

// ２軸連続補間
typedef struct _DATA_2CIP	
{
	USHORT	Command;	// 命令番号（CMD_IP_2ST, CMD_IP_CW, CMD_IP_CCWのいずれかをセットする）
	USHORT	Speed;		// 速度（指定する場合は１?８０００、指定しない場合は０をセットする）
	long	EndP1;		// 終?（第１軸）
	long	EndP2;		// 終?（第２軸）
	long	Center1;	// ?弧中心?（第１軸）
	long	Center2;	// ?弧中心?（第２軸）
} DATA_2CIP;			// 注：第１軸、第２軸は、WR5で指定する

// ３軸連続補間
typedef struct _DATA_3CIP	
{
	long	EndP1;		// 終?（第１軸）
	long	EndP2;		// 終?（第２軸）
	long	EndP3;		// 終?（第３軸）
	USHORT	Speed;		// 速度（指定する場合は１?８０００、指定しない場合は０をセットする）
} DATA_3CIP;			// 注：第１軸、第２軸、第３軸は、WR5で指定する

#pragma pack(pop)


///////////////////////////////////////////////////////////////////////////
//
//						ドライバ関数
//
///////////////////////////////////////////////////////////////////////////

MC8000P_DLL_API bool __stdcall Nmc_Open(int No, bool IntrptFlg);			// ??ドをオ?プン
MC8000P_DLL_API bool __stdcall Nmc_Close(int No);							// ??ドをクロ?ズ
MC8000P_DLL_API bool __stdcall Nmc_CloseAll(void);							// ??ドを全てクロ?ズ

MC8000P_DLL_API bool __stdcall Nmc_GetBoardInfo(int No, USHORT* pDeviceID);	// ??ド情報取得
MC8000P_DLL_API long __stdcall Nmc_InPort(int No, long Adr);				// ??ドから??ト入力
MC8000P_DLL_API void __stdcall Nmc_OutPort(int No, long Adr, long Dat);		// ??ドへ??ト出力
MC8000P_DLL_API void __stdcall Nmc_WriteReg(int No, int IcNo, long RegNum, long Dat);// ??ドのレジス?書き込み
MC8000P_DLL_API long __stdcall Nmc_ReadReg(int No, int IcNo, long RegNum);			 // ??ドのレジス?読み込み

//
//MC8000P_DLL_API bool __stdcall Nmc_SetEvent(int No, LPTHREAD_START_ROUTINE UserFunc, LPVOID lpParameter);
																			// 割込みユ?ザ?関数の設定
//MC8000P_DLL_API bool __stdcall Nmc_ResetEvent(int No);						// 割込みユ?ザ?関数の設定を解除
//MC8000P_DLL_API bool __stdcall Nmc_ReadEvent(int No,
//											int IcNo,
//											long* Rr3X,
//											long* Rr3Y,
//											long* Rr3Z,
//											long* Rr3U
//											);				// 割込み発生時のRR3の値読み出し(読出し後クリア)
//MC8000P_DLL_API bool __stdcall Nmc_CheckEvent(int No,
//											int IcNo,
//											long* Rr3X,
//											long* Rr3Y,
//											long* Rr3Z,
//											long* Rr3U
//											);				// 割込み発生時のRR3の値読み出し(読出し後クリアせず)


// 命令・リセット
MC8000P_DLL_API void __stdcall Nmc_Reset(int No, int IcNo);								// リセット
MC8000P_DLL_API void __stdcall Nmc_Command(int No, int IcNo, int axis, int cmd);		// 軸指定命令書込み（コ?ンド実行）
MC8000P_DLL_API void __stdcall Nmc_Command_IP(int No, int IcNo, int cmd);				// 補間命令書込み?（コ?ンド実行）

// ライトレジス?
MC8000P_DLL_API void __stdcall Nmc_WriteReg0(int No, int IcNo, long wdata);				// ライトレジス?０設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg1(int No, int IcNo, int axis, long wdata);	// ライトレジス?１設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg2(int No, int IcNo, int axis, long wdata);	// ライトレジス?２設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg3(int No, int IcNo, int axis, long wdata);	// ライトレジス?３設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg4(int No, int IcNo, long wdata);				// ライトレジス?４設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg5(int No, int IcNo, long wdata);				// ライトレジス?５設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg6(int No, int IcNo, long wdata);				// ライトレジス?６設定
MC8000P_DLL_API void __stdcall Nmc_WriteReg7(int No, int IcNo, long wdata);				// ライトレジス?７設定							

// リ?ドレジス?
MC8000P_DLL_API long __stdcall Nmc_ReadReg0(int No, int IcNo);							// リ?ドレジス?０読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadReg1(int No, int IcNo, int axis);				// リ?ドレジス?１読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadReg2(int No, int IcNo, int axis);				// リ?ドレジス?２読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadReg4(int No, int IcNo);							// リ?ドレジス?４読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadReg5(int No, int IcNo);							// リ?ドレジス?５読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadReg6(int No, int IcNo);							// リ?ドレジス?６読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadReg7(int No, int IcNo);							// リ?ドレジス?７読み出し

// パラメ??設定
MC8000P_DLL_API void __stdcall Nmc_Range(int No, int IcNo, int axis, long wdata);		// レンジ設定
MC8000P_DLL_API void __stdcall Nmc_Jerk(int No, int IcNo, int axis, long wdata);		// 加速度増加率(加加速度)(K)設定
MC8000P_DLL_API void __stdcall Nmc_Acc(int No, int IcNo, int axis, long wdata);			// 加速度(A)設定
MC8000P_DLL_API void __stdcall Nmc_Dec(int No, int IcNo, int axis, long wdata);			// 減速度(D)設定
MC8000P_DLL_API void __stdcall Nmc_StartSpd(int No, int IcNo, int axis, long wdata);	// 初速度(SV)設定
MC8000P_DLL_API void __stdcall Nmc_Speed(int No, int IcNo, int axis, long wdata);		// ドライブ速度(V)設定
MC8000P_DLL_API void __stdcall Nmc_Pulse(int No, int IcNo, int axis, long wdata);		// 出力パルス数?補間終?(P)設定 (VC)
MC8000P_DLL_API void __stdcall Nmc_DecP(int No, int IcNo, int axis, ULONG wdata);		// ?ニュアル減速?(DP)設定 (VC)
MC8000P_DLL_API void __stdcall Nmc_Center(int No, int IcNo, int axis, long wdata);		// ?弧中心?(C)設定    ※MCX314As 専用
MC8000P_DLL_API void __stdcall Nmc_Lp(int No, int IcNo, int axis, long wdata);			// ?理位置カウン?(LP)設定
MC8000P_DLL_API void __stdcall Nmc_Ep(int No, int IcNo, int axis, long wdata);			// 実位置カウン?(EP)設定
MC8000P_DLL_API void __stdcall Nmc_CompP(int No, int IcNo, int axis, long wdata);		// COMP+(CP)設定
MC8000P_DLL_API void __stdcall Nmc_CompM(int No, int IcNo, int axis, long wdata);		// COMP-(CM)設定
MC8000P_DLL_API void __stdcall Nmc_AccOfst(int No, int IcNo, int axis, long wdata);		// 加速カウン?オフセット(AO)設定
MC8000P_DLL_API void __stdcall Nmc_DJerk(int No, int IcNo, int axis, long wdata);		// 減速度増加率(L)設定  ※MCX314As 専用
MC8000P_DLL_API void __stdcall Nmc_HomeSpd(int No, int IcNo, int axis, long wdata);		// 原?検出速度(HV)設定

// その他のモ?ド設定
MC8000P_DLL_API void __stdcall Nmc_ExpMode(int No, int IcNo, int axis, long EM6_data, long EM7_data);	// 拡張モ?ド(EM)設定         ※MCX314As 専用
MC8000P_DLL_API void __stdcall Nmc_SyncMode(int No, int IcNo, int axis, long SM6_data, long SM7_data);	// 同期動作モ?ド(SM)設定     ※MCX314As 専用
MC8000P_DLL_API void __stdcall Nmc_HomeMode(int No, int IcNo, int axis, long WR6_data);					// 自動原?出しモ?ド(HM)設定 ※MCX304 専用

// デ??読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadLp(int No, int IcNo, int axis);				// ?理位置カウン?値(LP)読み出し 
MC8000P_DLL_API long __stdcall Nmc_ReadEp(int No, int IcNo, int axis);				// 実位置カウン?値(EP)読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadSpeed(int No, int IcNo, int axis);			// 現在ドライブ速度(CV)読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadAccDec(int No, int IcNo, int axis);			// 現在加?減速度(CA)読み出し
MC8000P_DLL_API long __stdcall Nmc_ReadSyncBuff(int No, int IcNo, int axis);		// 同期バッフ?レジス?(BR)読み出し  ※MCX314As 専用

MC8000P_DLL_API int __stdcall Nmc_GetDriveStatus(int No, int IcNo, int axis);		// ドライブ状態取得	0:ドライブ終了、0以外：ドライブ中
MC8000P_DLL_API int __stdcall Nmc_GetCNextStatus(int No, int IcNo);					// 連続補間次デ??書込み可?状態取得	0:次デ??書込み不可、0以外：次デ??書込み可?  ※MCX314As 専用
MC8000P_DLL_API int __stdcall Nmc_GetBpSc(int No, int IcNo);						// ＢＰ補間ス?ックカウン?取得 0?3  ※MCX314As 専用

// 書き込み・読み出し
MC8000P_DLL_API void __stdcall Nmc_WriteRegSetAxis(int No, int IcNo, int axis, int RegNumber, long wdata);	// ライトレジス?書き込み?軸設定(WR1?3)
MC8000P_DLL_API long __stdcall Nmc_ReadRegSetAxis(int No, int IcNo, int axis, int RegNumber);				// リ?ドレジス?読み出し?軸設定(RR1?3)
MC8000P_DLL_API void __stdcall Nmc_WriteData(int No, int IcNo, int axis, int cmd, long wdata);				// デ??書き込み(パラメ??)
MC8000P_DLL_API void __stdcall Nmc_WriteData2(int No, int IcNo, int axis, int cmd, long WR6_data, long WR7_data);// デ??書き込み(拡張モ?ド、同期モ?ド)  ※MCX314As 専用
MC8000P_DLL_API long __stdcall Nmc_ReadData(int No, int IcNo, int axis, int cmd);							// デ??読み出し 

// 補間（ＢＰ補間?連続補間）  ※MCX314As 専用

// ２軸ＢＰ補間実行
MC8000P_DLL_API DWORD __stdcall Nmc_2BPExec(int No, int IcNo, DATA_2BP* pData2Bp, int DataCnt, int IpAxis, bool ContinueFlg = FALSE);
// ３軸ＢＰ補間実行
MC8000P_DLL_API DWORD __stdcall Nmc_3BPExec(int No, int IcNo, DATA_3BP* pData3Bp, int DataCnt, int IpAxis, bool ContinueFlg = FALSE);
// ２軸ＢＰ補間実行（バックグラウンドで実行）
MC8000P_DLL_API DWORD __stdcall Nmc_2BPExec_BG(HWND User_hWnd, int No, int IcNo, DATA_2BP* pData2Bp, int DataCnt,
											   int IpAxis, bool ContinueFlg = FALSE);
// ３軸ＢＰ補間実行（バックグラウンドで実行）
MC8000P_DLL_API DWORD __stdcall Nmc_3BPExec_BG(HWND User_hWnd, int No, int IcNo, DATA_3BP* pData3Bp, int DataCnt,
											   int IpAxis, bool ContinueFlg = FALSE);
// ２軸連続補間実行
MC8000P_DLL_API DWORD __stdcall Nmc_2CIPExec(int No, int IcNo, DATA_2CIP* pData2Cip, int DataCnt,
											 int IpAxis, bool SpdChgFlg = FALSE, bool ContinueFlg = FALSE);
// ３軸連続補間実行
MC8000P_DLL_API DWORD __stdcall Nmc_3CIPExec(int No, int IcNo, DATA_3CIP* pData3Cip, int DataCnt,
											 int IpAxis, bool SpdChgFlg = FALSE, bool ContinueFlg = FALSE);
// ２軸連続補間実行（バックグラウンドで実行）
MC8000P_DLL_API DWORD __stdcall Nmc_2CIPExec_BG(HWND User_hWnd, int No, int IcNo, DATA_2CIP* pData2Cip,
												int DataCnt, int IpAxis, bool SpdChgFlg = FALSE, bool ContinueFlg = FALSE);
// ３軸連続補間実行（バックグラウンドで実行）
MC8000P_DLL_API DWORD __stdcall Nmc_3CIPExec_BG(HWND User_hWnd, int No, int IcNo, DATA_3CIP* pData3Cip,
												int DataCnt, int IpAxis, bool SpdChgFlg = FALSE, bool ContinueFlg = FALSE);
// 補間を中断する（補間ドライブを即停?し、上記の補間?ＰＩで実行中の補間処理を終了する）
MC8000P_DLL_API bool __stdcall Nmc_IPStop(int No, int IcNo);

// 補間終了時に受け取ったメッセ?ジ(wParam)から??ド番号とＩＣ番号を取得する
MC8000P_DLL_API void __stdcall Nmc_IPGetMsgNo(int wParam, int* pNo, int* pIcNo);

}
#endif

#endif	// _MC8000P_DLL_H_

