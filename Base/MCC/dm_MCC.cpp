//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//--- 1. Type A(Action) & I(Information) & S(Signal) 로그 형식은 ------------
//---    ex : SaveMCCLog("STG_FW","START/END");                  ------------
//---    ex : SaveMCCLog("HEAD1_POS","10234.2");                 ------------
//---                                                            ------------
//--- 2. Type E(Error) & W(Warning) 로그 형식은                  ------------
//---    ex : SaveMCCLog("H", "SET", "1000", "EQP_ERROR");       ------------
//---                                                            ------------
//--- 3. MCC 로그 파일은 "Bin\\Ini\\MCC\\" 폴더에 생성된다.      ------------
//---                                                            ------------
//--- 4. 첫번째 방식 : FTP공유폴더를 네트웍드라이브로 연결       ------------
//---    하여 파일생성후 네트워드라이브로 파일 Copy방식          ------------
//---                                                            ------------
//--- 5. 두번째 방식 : FTP 전송                                  ------------
//---                                                            ------------
//--- 6. MCC_LIST 파일 수정 또는 추가시 "Ini\\MCC_LIST.csv"      ------------
//---    파일을 수정 (구분자는 "," 콤마로 구분된다.)             ------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// JJangse 13.02.04 : MCC 관련 작업
#include <vcl.h>
#include <stdio.h>
#include <IniFiles.hpp>
#pragma hdrstop

//#include "dm_MCC.h"
//#include "dm_Func.h"
//#include "u_CIMGlobalVar.h"
//#include "dm_Client.h"
//#include "dm_DllLoad.h"


#include "dm_MCC.h"
#include "uDMCIMComm.h"
#include "uXMLEtcData.h"
#include "uThrLogObject.h"
#include "uLogCommon.h"
#include "DateUtils.hpp"
#include "uHWEngineObject.h"
#include "uXMLSpeedData.h"
#include "uMCCLog.h"
#include "clsMCC.h"
#include "uAutoMeasure.h"
#include "uXMLRunData.h"
#include "uAutoGlassAlign.h"
#include "uAutoRun.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "IdExplicitTLSClientServerBase"
#pragma resource "*.dfm"
S_MCC      s_MCC;
S_NAME     s_Name;
S_GLASS    s_GLASS;

TdmMCC *dmMCC;

void SaveMCCLog(String msg, String proc)
{
//	if( s_SysLoad.SR_MCC == true && s_SysLoad.SR_ECS == true && CIM_STATE.CONNECT == true)
//	if( DMCIMComm->Connected == true )//&& MCCUsed == true)
//	{
		try
	    {
	    	String sYYYY   = FormatDateTime("YYYY", Now());
	    	String sMM     = FormatDateTime("MM", Now());
	    	String sDD     = FormatDateTime("DD", Now());
	    	String shh     = FormatDateTime("hh", Now());
	    	String smm     = FormatDateTime("nn", Now());
	    	String sss     = FormatDateTime("ss", Now());
	    	String szzz    = FormatDateTime("zzz", Now());

	    	String DateTime   = sMM + sDD + "_" + shh + smm + "_" + sss + "." + szzz;
	    	String DateTime1  = sYYYY + sMM + sDD + shh + smm + sss;

	    	// Display
	    	String Log        = DateTime + "/" + msg + "/" + proc;
			//DMF->SaveLog[LogProber] = Log;
	    	//---------------------------------

	    	dmMCC->SaveMCCLogFile(DateTime, msg, proc);        //tmp
		}
	    __finally
		{
		}
//	}
}
//---------------------------------------------------------------------------
//-------- Type E : SaveMCCLog(H/L, SET/RESET, ALARM_CODE, ALARM_TXT) -------
//-------- Type W : SaveMCCLog(H/L, SET/RESET, ALARM_CODE, ALARM_TXT) -------
//---------------------------------------------------------------------------
void SaveMCCLog(String ALHL, String Type, String ALID, String ALTX)
{
//	if( s_SysLoad.SR_MCC == true && s_SysLoad.SR_ECS == true && CIM_STATE.CONNECT == true)
	if( DMCIMComm->Connected == true )//&& MCCUsed == true)
	{
	    try
		{
	    	String sYYYY   = FormatDateTime("YYYY", Now());
			String sMM     = FormatDateTime("MM", Now());
	    	String sDD     = FormatDateTime("DD", Now());
	    	String shh     = FormatDateTime("hh", Now());
	    	String smm     = FormatDateTime("mm", Now());
	    	String sss     = FormatDateTime("ss", Now());
	    	String szzz    = FormatDateTime("zzz", Now());

	    	String DateTime = sMM + sDD + "_" + shh + smm + "_" + sss + "." + szzz;
	    	String msg      = Type + "=" + ALID + "=" + ALTX;

	    	// Display
	    	String Log = DateTime + "/" + msg;
			//DMF->SaveLog[LogProber] = Log;
	    	//---------------------------------

	    	if( ALHL == "H" ) { ALHL = "E"; } //Heavy Alarm
	    	else              { ALHL = "W"; } //Light Alarm

	    	dmMCC->SaveMCCLogFile(DateTime, msg, ALHL);               //tmp
		}
	    __finally
		{
		}
	}
}
//---------------------------------------------------------------------------

void TdmMCC::SaveMCCLogFile(String time, String ActionName, String flag)
{
	AnsiString tmp = "";
	int MCnt = 0;

	if( flag == "E" || flag == "W" )
	{
// JJangse 15.02.25 : MCC관련 작업
//		tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s", time, UpperCase(s_GLASS.EQP_ID), UpperCase(flag),
//						UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//						UpperCase(ActionName));

//jeonjaehoon 20170214 : MCC 관련 bug 수정(lot, glass 등 정보들이 default 값으로 들어가고 있었음
//		tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s", time, "DCTU", UpperCase(flag),
//						UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//						UpperCase(ActionName));
//		tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s", time, "DCTU", UpperCase(flag),
//						UpperCase(RUN_GLASSDATA.STEPID), UpperCase(RUN_GLASSDATA.H_GLASSID), UpperCase(RUN_GLASSDATA.LOTID),
//						UpperCase(RUN_GLASSDATA.HOSTPPID), UpperCase(ActionName));
//Shinbh 20200720	:	MCC 새로운 버전 적용 수정
//		tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s", time, "DCTU", UpperCase(flag),
//						UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
//						UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
//						UpperCase(ActionName));
//
//							tmp = time + "," + "DCTU" + "," + UpperCase(flag) + ",";
//							tmp += UpperCase(RunData->RunData["GLASS"]["STEP_ID"])+ ",";
//							tmp += UpperCase(RunData->RunData["GLASS"]["GLASSID"])+ ",";
//							tmp += UpperCase(RunData->RunData["GLASS"]["LOTID"])+ ",";
//							tmp += UpperCase(RunData->RunData["GLASS"]["PPID"])+ ",";
//							tmp += UpperCase(ActionName);
// Shinsw 2024.09.03 : RunData -> CIM Glass 변경.
		tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s", time, "DCTU", UpperCase(flag),
						UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
						UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
						UpperCase(ActionName));

							tmp = time + "," + "DCTU" + "," + UpperCase(flag) + ",";
							tmp += UpperCase(RunData->RunData["GLASS"]["STEP_ID"])+ ",";
							tmp += UpperCase(RunData->RunData["GLASS"]["GLASSID"])+ ",";
							tmp += UpperCase(RunData->RunData["GLASS"]["LOTID"])+ ",";
							tmp += UpperCase(RunData->RunData["GLASS"]["PPID"])+ ",";
							tmp += UpperCase(ActionName);

		if( tmp != "" ) MccLog_T->Add(tmp);
	}
	else
	{
		for(int i=1; i<s_MCC.Item_Cnt; i++)
		{
			if( s_MCC.Name[i] == ActionName )
			{
				if( s_MCC.Type[i] == "A" || s_MCC.Type[i] == "S" )
				{
// JJangse 15.02.25 : MCC관련 작업
//					tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, UpperCase(s_GLASS.EQP_ID), UpperCase(s_MCC.Type[i]),
//							UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//							UpperCase(ActionName),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]),UpperCase(flag) );
					if( s_MCC.MCountUsed[i] == "O" )
					{
						if( ActionName.Pos("ALIGN") > 0)
						{
							MCnt = AutoGlassAlign->AlignCnt;
						}
						else if( ActionName.Pos("SUB_") > 0 )
						{
                            MCnt = AutoMeasure->SubSitecnt;
                        }
						else
						{
						//Shinbh	20201210	:	[Modify] ActionName_Mea Point Count
							MCnt = AutoMeasure->ProcessingCnt;
						}
						ActionName = ActionName + IntToStr(MCnt);
//-----------------------------------------------------------------------------------------------
//						if( UpperCase(flag) == "START" )	//END신호올때 Count 하는 것 방지용
//						{
//							MCnt = s_MCC.MCC_Item_Cnt[i]++;
//							ActionName = ActionName + IntToStr(MCnt);
//						}
//						else
//						{
//							MCnt = s_MCC.MCC_Item_Cnt[i]-1;
//							ActionName = ActionName + IntToStr(MCnt);
//                        }
					}
//jeonjaehoon 20170214 : MCC 관련 bug 수정(lot, glass 등 정보들이 default 값으로 들어가고 있었음
//					tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//							UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//							UpperCase(ActionName),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]),UpperCase(flag) );
//					tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//							UpperCase(RUN_GLASSDATA.STEPID), UpperCase(RUN_GLASSDATA.H_GLASSID), UpperCase(RUN_GLASSDATA.LOTID),
//							UpperCase(RUN_GLASSDATA.HOSTPPID), UpperCase(ActionName),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]),UpperCase(flag) );
//Shinbh 20200720	:	MCC 새로운 버전 적용 수정
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//							UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
//							UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
//							UpperCase(ActionName),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]),UpperCase(flag) );

							tmp = time + "," + "DCTU" + "," + s_MCC.Type[i] + ",";
							tmp += UpperCase(RunData->RunData["GLASS"]["STEP_ID"])+ ",";
							if( ActionName == "HALF_COMPONENT_IN" )
							{
								tmp += UpperCase(RunData->RunData["GLASS"]["GLASSID_A"]) + "="
									 + UpperCase(RunData->RunData["GLASS"]["GLASSID_B"])+ ",";
							}
							else
							{
								tmp += UpperCase(RunData->RunData["GLASS"]["GLASSID"])+ ",";
                            }
							tmp += UpperCase(RunData->RunData["GLASS"]["LOTID"])+ ",";
							tmp += UpperCase(RunData->RunData["GLASS"]["PPID"])+ ",";
							tmp += ActionName+ "=";
							tmp += s_MCC.From[i]+ "=";
							tmp += s_MCC.To[i]+ "=";
							tmp += flag;

							//For Nestec
//							tmp =  s_MCC.Type[i].UpperCase() + "," + UpperCase(ActionName) + "=" +
//									UpperCase(s_MCC.From[i])+ "=" + UpperCase(s_MCC.To[i]) + "=" + UpperCase(flag) ;

				}
				else if( s_MCC.Type[i] == "I" )
				{

				}
				else if( s_MCC.Type[i] == "V" )
				{
					if( s_MCC.Name[i] == "CEID_16" || s_MCC.Name[i] == "CEID_17" )
	    			{
						String e_name = "";

	    				if( s_MCC.Name[i] == "CEID_16" ) e_name = "COMPONENT_IN";
						else 							 e_name = "COMPONENT_OUT";
// JJangse 15.02.25 : MCC관련 작업
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, UpperCase(s_GLASS.EQP_ID), UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(e_name),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]) );

//jeonjaehoon 20170214 : MCC 관련 bug 수정(lot, glass 등 정보들이 default 값으로 들어가고 있었음
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(e_name),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]) );
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(RUN_GLASSDATA.STEPID), UpperCase(RUN_GLASSDATA.H_GLASSID), UpperCase(RUN_GLASSDATA.LOTID),
//								UpperCase(RUN_GLASSDATA.HOSTPPID), UpperCase(ActionName),UpperCase(e_name),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]) );
	//Shinbh 20200720	:	MCC 새로운 버전 적용 수정
						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
							UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
							UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
							UpperCase(ActionName),UpperCase(e_name),UpperCase(s_MCC.From[i]),UpperCase(s_MCC.To[i]) );


					}
					else if( s_MCC.Name[i] == "CEID_51" )
					{
// JJangse 15.02.25 : MCC관련 작업
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s", time, UpperCase(s_GLASS.EQP_ID), UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(CIM_STATE.PRSTATE),UpperCase(CIM_STATE.PRSTATE) );

//jeonjaehoon 20170214 : MCC 관련 bug 수정(lot, glass 등 정보들이 default 값으로 들어가고 있었음
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(CIM_STATE.PRSTATE),UpperCase(CIM_STATE.PRSTATE) );
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(RUN_GLASSDATA.STEPID), UpperCase(RUN_GLASSDATA.H_GLASSID), UpperCase(RUN_GLASSDATA.LOTID),
//								UpperCase(RUN_GLASSDATA.HOSTPPID), UpperCase(ActionName),UpperCase(CIM_STATE.PRSTATE),UpperCase(CIM_STATE.PRSTATE) );
//Shinbh 20200720	:	MCC 새로운 버전 적용 수정
						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
							UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
							UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
							UpperCase(ActionName),UpperCase(CIM_STATE.EQPSTATE),UpperCase(CIM_STATE.EQPSTATE),"","" );

					}
					else if( s_MCC.Name[i] == "CEID_53" )
					{
// JJangse 15.02.25 : MCC관련 작업
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s=%s", time, UpperCase(s_GLASS.EQP_ID), UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(CIM_STATE.EQPSTATE),UpperCase(CIM_STATE.EQPSTATE),"","" );

//jeonjaehoon 20170214 : MCC 관련 bug 수정(lot, glass 등 정보들이 default 값으로 들어가고 있었음
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(CIM_STATE.EQPSTATE),UpperCase(CIM_STATE.EQPSTATE),"","" );
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(RUN_GLASSDATA.STEPID), UpperCase(RUN_GLASSDATA.H_GLASSID), UpperCase(RUN_GLASSDATA.LOTID),
//								UpperCase(RUN_GLASSDATA.HOSTPPID), UpperCase(ActionName),UpperCase(CIM_STATE.EQPSTATE),UpperCase(CIM_STATE.EQPSTATE),"","" );
//Shinbh 20200720	:	MCC 새로운 버전 적용 수정
						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
							UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
							UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
							UpperCase(ActionName),UpperCase(CIM_STATE.EQPSTATE),UpperCase(CIM_STATE.EQPSTATE),"","" );

					}
					else if( s_MCC.Name[i] == "CEID_131" )
					{
// JJangse 15.02.25 : MCC관련 작업
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s", time, UpperCase(s_GLASS.EQP_ID), UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(s_GLASS.PPID),UpperCase(s_GLASS.PPID) );

//jeonjaehoon 20170214 : MCC 관련 bug 수정(lot, glass 등 정보들이 default 값으로 들어가고 있었음
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(s_GLASS.STEP_ID), UpperCase(s_GLASS.GLASS_ID), UpperCase(s_GLASS.LOT_ID), UpperCase(s_GLASS.PPID),
//								UpperCase(ActionName),UpperCase(s_GLASS.PPID),UpperCase(s_GLASS.PPID) );
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//								UpperCase(RUN_GLASSDATA.STEPID), UpperCase(RUN_GLASSDATA.H_GLASSID), UpperCase(RUN_GLASSDATA.LOTID),
//								UpperCase(RUN_GLASSDATA.HOSTPPID), UpperCase(ActionName),UpperCase(RUN_GLASSDATA.HOSTPPID),UpperCase(RUN_GLASSDATA.HOSTPPID) );
//Shinbh 20200720	:	MCC 새로운 버전 적용 수정
//						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
//							UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
//							UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
//							UpperCase(ActionName),UpperCase(DMCIMComm->GlassData["GLASSID"]),UpperCase(DMCIMComm->GlassData["PPID"]) );
						tmp.sprintf("%s,%s,%s,%s,%s,%s,%s,%s=%s=%s=%s", time, "DCTU", UpperCase(s_MCC.Type[i]),
							UpperCase(RunData->RunData["GLASS"]["STEP_ID"]), UpperCase(RunData->RunData["GLASS"]["GLASSID"]),
							UpperCase(RunData->RunData["GLASS"]["LOTID"]),  UpperCase(RunData->RunData["GLASS"]["PPID"])   ,
							UpperCase(ActionName),UpperCase(RunData->RunData["GLASS"]["GLASSID"]),UpperCase(RunData->RunData["GLASS"]["PPID"]) );

					}
				}
				if( tmp != "" && s_MCC.Type[i] == "I" )	MccLog_I->Add(tmp);
				else if( tmp != "" ) 				    MccLog_T->Add(tmp);
			}
		}
	}

}

__fastcall TdmMCC::TdmMCC(TComponent* Owner)
	: TDataModule(Owner)
{

	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
	if(EtcData->Value["MCC USED"]["Value"] == "TRUE")  { MCCUsed = true; }
	else											   { MCCUsed = false;}

	EQP_Name = EtcData->Value["EQP NAME"]["Value"] ;


	MCCInit();
	MCCListFileLoad ();

	CrMcc = new TCriticalSection;


	MccLog_IDX = new TStringList;

}
//---------------------------------------------------------------------------


void __fastcall TdmMCC::DataModuleDestroy(TObject *Sender)
{
	tmrMCC->Enabled = false;
	MccLog_T->Clear();
	MccLog_I->Clear();
	MccLog_IDX->Clear();

	delete MccLog_T;
	delete MccLog_I;
	delete MccLog_IDX;

	delete CrMcc;
//	delete dmMCC;
}
//---------------------------------------------------------------------------

void TdmMCC::MCCInit()
{
	MccLog_T = new TStringList;
	MccLog_I = new TStringList;

	MCCRead();

	s_MCC.flag       = false;

//	if( s_EQP.Number == 1 )
//	{
//		s_GLASS.EQP_ID   = s_EQP.Name1;
//	}
//	else
//	{
//		s_GLASS.EQP_ID   = s_EQP.Name2;
//	}
	//-----------------------------------------------------------
	s_GLASS.EQP_ID   = EQP_Name;
	s_GLASS.STEP_ID  = "STEPID";
	s_GLASS.GLASS_ID = "GLASSID";
	s_GLASS.LOT_ID   = "LOTID";
	s_GLASS.PPID     = "PPID";

	tmrMCC->Enabled   = true;

	StartTime = Now();
	ILogTime  = Now();
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//------------------ [ Ini\\MCC_LIST.csv ] File Read ------------------------
//---------------------------------------------------------------------------
void TdmMCC::MCCListFileLoad()
{
	int Item_Cnt = 0;

	char tmp1[128]      = "";
	char buffer1[1024] = "";

	AnsiString FileName = "";
	AnsiString path		= "";
	AnsiString msg      = "";

	FILE *fp_data;

	path     = ExtractFilePath(Application->ExeName) + "Ini\\MCC_LIST.csv";
	FileName = path;

	if( !FileExists(path) )
	{
		MessageDlg("File not Exist. Please File Check.!!!!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	strcpy(tmp1,FileName.c_str());

	fp_data = fopen(tmp1,"r");

	if( fp_data == NULL )
	{
		MessageDlg("Unable to read from the File.", mtWarning, TMsgDlgButtons() << mbOK, 0);
	}

	while(myfgets_stand(buffer1,fp_data))
	{
		if( Item_Cnt != 0 )
		{
			strcpy(tmp1, strtok(buffer1,","));
			s_MCC.No[Item_Cnt] = atoi(tmp1);   // No
			strcpy(tmp1, strtok(NULL,","));
			s_MCC.Type[Item_Cnt] = tmp1;       // Type
			strcpy(tmp1, strtok(NULL,","));
			s_MCC.Name[Item_Cnt] = tmp1;       // Name
			strcpy(tmp1, strtok(NULL,","));
			s_MCC.From[Item_Cnt] = tmp1;       // From
			strcpy(tmp1, strtok(NULL,","));
			s_MCC.To[Item_Cnt] = tmp1;         // To
			strcpy(tmp1, strtok(NULL,","));
			s_MCC.MCountUsed[Item_Cnt] = tmp1;     // MCount - Item Count Used X,O
//			strcpy(tmp1, strtok(NULL,","));
//			s_MCC.Unit[Item_Cnt] = tmp1;     // MCount - Item Count Used X,O
		}

		//I LIST 용량이 많아져 처리를 쉽게 하기 위해 HASH_MAP 에 따로 추가
		if( s_MCC.Type[Item_Cnt] == "I" )
		{
			s_MccParam mccparam;

			mccparam.Name = s_MCC.Name[Item_Cnt];
			mccparam.Value= "";
			mccparam.Unit = s_MCC.Unit[Item_Cnt];

			MccList_I[mccparam.Name.c_str()] = mccparam;
		}
		Item_Cnt++;
	}
	s_MCC.Item_Cnt = Item_Cnt;

	// Display
	msg = "MCC_LIST Count : " + IntToStr(s_MCC.Item_Cnt);
	LogEqp->AddLog(msg);
//	DMF->SaveLog[LogProber] = msg;
	//--------------------------------------------------

	fclose(fp_data);
}

void TdmMCC::MCCRead()
{
	String Path = ExtractFilePath(Application->ExeName) + "ini\\MCC.ini";

	TIniFile *Inifiles = new TIniFile(Path);

	s_MCC.IP              =  Inifiles->ReadString("MCC", "IP"       , "");
	s_MCC.Path            =  Inifiles->ReadString("MCC", "PATH"     , "");
	s_MCC.NetPath         =  Inifiles->ReadString("MCC", "NETPATH"  , "");
	s_MCC.ID              =  Inifiles->ReadString("MCC", "ID"       , "");
	s_MCC.PW              =  Inifiles->ReadString("MCC", "PW"       , "");
	s_MCC.Time            =  Inifiles->ReadInteger("MCC", "INTERVAL", 60);
	s_MCC.Enable          =  Inifiles->ReadBool("MCC", "ENABLED"    , "");
	s_MCC.LogFileDate     =  Inifiles->ReadString("MCC", "DATE"     , "");
	s_MCC.LogFileFullName_T =  Inifiles->ReadString("MCC", "FULLNAME_T" , "C:\\Probe_FTP\\");
	s_MCC.LogFileFullName_I =  Inifiles->ReadString("MCC", "FULLNAME_I" , "C:\\Probe_FTP\\");

	delete Inifiles;

}
//------------------------------------------------------------------------------

void TdmMCC::MCCWrite()
{
	String Path = ExtractFilePath(Application->ExeName) + "Ini\\MCC.ini";

	TIniFile *Inifiles = new TIniFile(Path);

	Inifiles->WriteString("MCC", "IP"       , s_MCC.IP              );
	Inifiles->WriteString("MCC", "PATH"     , s_MCC.Path            );
	Inifiles->WriteString("MCC", "NETPATH"  , s_MCC.NetPath         );
	Inifiles->WriteString("MCC", "ID"       , s_MCC.ID              );
	Inifiles->WriteString("MCC", "PW"       , s_MCC.PW              );
	Inifiles->WriteFloat("MCC", "INTERVAL"  , s_MCC.Time            );
	Inifiles->WriteBool("MCC", "ENABLED"    , s_MCC.Enable          );
	Inifiles->WriteString("MCC", "DATE"     , s_MCC.LogFileDate     );
	Inifiles->WriteString("MCC", "FULLNAME_T" , s_MCC.LogFileFullName_T );
	Inifiles->WriteString("MCC", "FULLNAME_I" , s_MCC.LogFileFullName_I );

	delete Inifiles;
}
//------------------------------------------------------------------------------

void __fastcall TdmMCC::tmrMCCTimer(TObject *Sender)
{
//	if( s_SysLoad.SR_MCC == true && s_SysLoad.SR_ECS == true && CIM_STATE.CONNECT == true)
//	if( DMCIMComm->Connected == true )//&& MCCUsed == true)
//	{
		if( DMCIMComm->Connected == false )	return;
		if( MilliSecondOfTheDay(Now() - ILogTime) > 1000 )
		{

			ILogMake();
        	ILogTime = Now();
        }

		if( MccLog_T->Count > 0 )
		{
			//iComma = MccLog_T->Strings[0].Pos(",");
			//Data1 = MccLog_T->Strings[0].SubString(iComma + 1, MccLog_T->Strings[0].Length());
			Data1 = MccLog_T->Strings[0];
			if( Data1 != "" || Data1 != NULL )
			{
				DMCIMComm->FireEvent("MCC_UPLOAD_REPORT",Data1,"T");
            }

			MccLog_T->Delete(0);
		}

		if( MccLog_I->Count > 0 )
		{
			//iComma = MccLog_I->Strings[0].Pos(",");
			//Data1 = MccLog_I->Strings[0].SubString(iComma + 1, MccLog_I->Strings[0].Length());
			Data1 = MccLog_I->Strings[0];
			DMCIMComm->FireEvent("MCC_UPLOAD_REPORT",Data1,"I");
			MccLog_I->Delete(0);
		}

		if( MccLog_IDX->Count > 0 )
		{
            Data1 = "";
			DMCIMComm->FireEvent("MCC_UPLOAD_REPORT",Data1,"index");
			MccLog_IDX->Delete(0);
        }
//	}
}
//---------------------------------------------------------------------------

void TdmMCC::ILogValueSet(String name, String Value)
{
	hash_map<const wchar_t*, s_MccParam>::iterator itr = MccList_I.find(name.c_str()) ;
	if( Value == "" )	Value = "0";
	if( itr != MccList_I.end())
	{
		itr->second.Value = Value;
	}
}

void TdmMCC::ILogMake()
{
	ILogSet();

	String DateTime = FormatDateTime("MMDD_hhmm_ss.zzz",Now());
	String msg = DateTime + ",I";

	for(int i=1; i<s_MCC.Item_Cnt; i++)
	{
		if( s_MCC.Type[i] == "I" )
		{
			String b = MccList_I.find(s_MCC.Name[i].c_str())->second.Value;
			msg += + "," + MccList_I.find(s_MCC.Name[i].c_str())->second.Value;
		}
	}
	MccLog_I->Add(msg);
}
//---------------------------------------------------------------------------

void TdmMCC::ILogSet()
{
	dmMCC->CrMcc->Enter();

	ILogValueSet("HEAD1_POS_X"			,FormatFloat("0.0",HWEngine->ReadLP["FRONT_LEFT_HEAD"]));
	ILogValueSet("HEAD1_POS_Y"			,FormatFloat("0.0",HWEngine->ReadLP["FRONT_GANTRY"]));
	ILogValueSet("SET_HEAD1_POS_X"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_LEFT_HEAD"]));
	ILogValueSet("SET_HEAD1_POS_Y"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_GANTRY"]));
	ILogValueSet("HEAD1_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("HEAD1_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("SET_HEAD1_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("SET_HEAD1_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("HEAD1_CAM_POS"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_LEFT_CAMERA"]));
	ILogValueSet("SET_HEAD1_CAM_POS"	,FormatFloat("0.0",HWEngine->ReadLP["FRONT_LEFT_CAMERA"]));
	ILogValueSet("HEAD1_CAM_SPD"		,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("SET_HEAD1_CAM_SPD"	,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("HEAD1_PIN_POS"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_LEFT_PUSHPULL"]));
	ILogValueSet("SET_HEAD1_PIN_POS"	,FormatFloat("0.0",HWEngine->ReadLP["FRONT_LEFT_PUSHPULL"]));
	ILogValueSet("HEAD1_PIN_SPD"		,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("SET_HEAD1_PIN_SPD"	,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("HEAD2_POS_X"			,FormatFloat("0.0",HWEngine->ReadLP["FRONT_RIGHT_HEAD"]));
	ILogValueSet("HEAD2_POS_Y"			,FormatFloat("0.0",HWEngine->ReadLP["FRONT_GANTRY"]));
	ILogValueSet("SET_HEAD2_POS_X"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_RIGHT_HEAD"]));
	ILogValueSet("SET_HEAD2_POS_Y"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_GANTRY"]));
	ILogValueSet("HEAD2_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("HEAD2_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("SET_HEAD2_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("SET_HEAD2_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("HEAD2_CAM_POS"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]));
	ILogValueSet("SET_HEAD2_CAM_POS"	,FormatFloat("0.0",HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]));
	ILogValueSet("HEAD2_CAM_SPD"		,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("SET_HEAD2_CAM_SPD"	,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("HEAD2_PIN_POS"		,FormatFloat("0.0",HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"]));
	ILogValueSet("SET_HEAD2_PIN_POS"	,FormatFloat("0.0",HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"]));
	ILogValueSet("HEAD2_PIN_SPD"		,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("SET_HEAD2_PIN_SPD"	,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("HEAD3_POS_X"			,FormatFloat("0.0",HWEngine->ReadLP["REAR_LEFT_HEAD"]));
	ILogValueSet("HEAD3_POS_Y"			,FormatFloat("0.0",HWEngine->ReadLP["REAR_GANTRY"]));
	ILogValueSet("SET_HEAD3_POS_X"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_LEFT_HEAD"]));
	ILogValueSet("SET_HEAD3_POS_Y"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_GANTRY"]));
	ILogValueSet("HEAD3_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("HEAD3_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("SET_HEAD3_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("SET_HEAD3_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("HEAD3_CAM_POS"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_LEFT_CAMERA"]));
	ILogValueSet("SET_HEAD3_CAM_POS"	,FormatFloat("0.0",HWEngine->ReadLP["REAR_LEFT_CAMERA"]));
	ILogValueSet("HEAD3_CAM_SPD"		,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("SET_HEAD3_CAM_SPD"	,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("HEAD3_PIN_POS"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_LEFT_PUSHPULL"]));
	ILogValueSet("SET_HEAD3_PIN_POS"	,FormatFloat("0.0",HWEngine->ReadLP["REAR_LEFT_PUSHPULL"]));
	ILogValueSet("HEAD3_PIN_SPD"		,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("SET_HEAD3_PIN_SPD"	,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("HEAD4_POS_X"			,FormatFloat("0.0",HWEngine->ReadLP["REAR_RIGHT_HEAD"]));
	ILogValueSet("HEAD4_POS_Y"			,FormatFloat("0.0",HWEngine->ReadLP["REAR_GANTRY"]));
	ILogValueSet("SET_HEAD4_POS_X"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_RIGHT_HEAD"]));
	ILogValueSet("SET_HEAD4_POS_Y"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_GANTRY"]));
	ILogValueSet("HEAD4_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("HEAD4_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("SET_HEAD4_SPD_X"		,SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
	ILogValueSet("SET_HEAD4_SPD_Y"		,SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
	ILogValueSet("HEAD4_CAM_POS"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_RIGHT_CAMERA"]));
	ILogValueSet("SET_HEAD4_CAM_POS"	,FormatFloat("0.0",HWEngine->ReadLP["REAR_RIGHT_CAMERA"]));
	ILogValueSet("HEAD4_CAM_SPD"		,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("SET_HEAD4_CAM_SPD"	,SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
	ILogValueSet("HEAD4_PIN_POS"		,FormatFloat("0.0",HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"]));
	ILogValueSet("SET_HEAD4_PIN_POS"	,FormatFloat("0.0",HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"]));
	ILogValueSet("HEAD4_PIN_SPD"		,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("SET_HEAD4_PIN_SPD"	,SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
	ILogValueSet("STG_SRVO_POS"			,FormatFloat("0.0",HWEngine->ReadLP["STAGE_INDEX"]));
	ILogValueSet("SET_STG_SRVO_POS"		,FormatFloat("0.0",HWEngine->ReadLP["STAGE_INDEX"]));
	ILogValueSet("STG_SRVO_SPD"			,SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
	ILogValueSet("SET_STG_SRVO_SPD"		,SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
	ILogValueSet("STG_THETA_POS"		,FormatFloat("0.0",HWEngine->ReadLP["STAGE_THETA"]));
	ILogValueSet("SET_STG_THETA_POS"	,FormatFloat("0.0",HWEngine->ReadLP["STAGE_THETA"]));
	ILogValueSet("STG_THETA_SPD"		,SpeedData->Value["STAGE"]["Theta Move"]["Value"]);
	ILogValueSet("SET_STG_THETA_SPD"	,SpeedData->Value["STAGE"]["Theta Move"]["Value"]);


	if( FDCValue.Length == 385 )
	{
		ILogValueSet("SW_MONI_CIM"					   , FDCValue[0]         );
		ILogValueSet("SW_MONI_EQP"					   , FDCValue[1]         );
		ILogValueSet("VIS_SAFETY_SENSING_UP01"	       , FDCValue[2]         );
		ILogValueSet("VIS_SAFETY_SENSING_UP02"   	   , FDCValue[3]         );
		ILogValueSet("VIS_SAFETY_SENSING_UP03"    	   , FDCValue[4]         );
		ILogValueSet("VIS_SAFETY_SENSING_UP04"    	   , FDCValue[5]         );
		ILogValueSet("VIS_SAFETY_SENSING_DOWN01"	   , FDCValue[6]         );
		ILogValueSet("VIS_SAFETY_SENSING_DOWN02"	   , FDCValue[7]         );
		ILogValueSet("VIS_SAFETY_SENSING_DOWN03"	   , FDCValue[8]         );
		ILogValueSet("VIS_SAFETY_SENSING_DOWN04"	   , FDCValue[9]         );
		ILogValueSet("TIME_STAGE_LOAD"				   , FDCValue[10]        );
		ILogValueSet("TIME_STAGE_UNLOAD"			   , FDCValue[11]        );
		ILogValueSet("TIME_CLAMP"					   , FDCValue[12]        );
		ILogValueSet("TIME_SHUTTER"					   , FDCValue[13]        );
		ILogValueSet("CNT_HEAD01_CONTACT"              , FDCValue[14]        );
		ILogValueSet("CNT_HEAD02_CONTACT"              , FDCValue[15]        );
		ILogValueSet("CNT_HEAD03_CONTACT"              , FDCValue[16]        );
		ILogValueSet("CNT_HEAD04_CONTACT"              , FDCValue[17]        );
		ILogValueSet("STATE_HEAD01_PIN_CONTACT"    	   , FDCValue[18]        );
		ILogValueSet("STATE_HEAD02_PIN_CONTACT"    	   , FDCValue[19]        );
		ILogValueSet("STATE_HEAD03_PIN_CONTACT"    	   , FDCValue[20]        );
		ILogValueSet("STATE_HEAD04_PIN_CONTACT"    	   , FDCValue[21]        );
		ILogValueSet("OFFSET01_HEAD01_VISION"    	   , FDCValue[22]        );
		ILogValueSet("OFFSET02_HEAD01_VISION"    	   , FDCValue[23]        );
		ILogValueSet("OFFSET01_HEAD02_VISION"    	   , FDCValue[24]        );
		ILogValueSet("OFFSET02_HEAD02_VISION"    	   , FDCValue[25]        );
		ILogValueSet("OFFSET01_HEAD03_VISION"    	   , FDCValue[26]        );
		ILogValueSet("OFFSET02_HEAD03_VISION"    	   , FDCValue[27]        );
		ILogValueSet("OFFSET01_HEAD04_VISION"    	   , FDCValue[28]        );
		ILogValueSet("OFFSET02_HEAD04_VISION"    	   , FDCValue[29]        );
		ILogValueSet("SPEED_HEAD01"					   , FDCValue[30]        );
		ILogValueSet("SPEED_HEAD02"					   , FDCValue[31]        );
		ILogValueSet("SPEED_FRONT_GANTRY"			   , FDCValue[32]        );
		ILogValueSet("SPEED_HEAD03"					   , FDCValue[33]        );
		ILogValueSet("SPEED_HEAD04"					   , FDCValue[34]        );
		ILogValueSet("SPEED_REAR_GANTRY"			   , FDCValue[35]        );
		ILogValueSet("POSITION_HEAD01"				   , FDCValue[36]        );
		ILogValueSet("POSITION_HEAD02"				   , FDCValue[37]        );
		ILogValueSet("POSITION_FRONT_GANTRY"		   , FDCValue[38]        );
		ILogValueSet("POSITION_HEAD03"				   , FDCValue[39]        );
		ILogValueSet("POSITION_HEAD04"				   , FDCValue[40]        );
		ILogValueSet("POSITION_REAR_GANTRY"			   , FDCValue[41]        );
		ILogValueSet("DISTANCE_HEAD01"				   , FDCValue[42]        );
		ILogValueSet("DISTANCE_HEAD02"				   , FDCValue[43]        );
		ILogValueSet("DISTANCE_FRONT_GANTRY"		   , FDCValue[44]        );
		ILogValueSet("DISTANCE_HEAD03"				   , FDCValue[45]        );
		ILogValueSet("DISTANCE_HEAD04"				   , FDCValue[46]        );
		ILogValueSet("DISTANCE_REAR_GANTRY"			   , FDCValue[47]        );
		ILogValueSet("TIME_LIFT_UP02"				   , FDCValue[48]        );
		ILogValueSet("TIME_LIFT_DOWN"				   , FDCValue[49]        );
		ILogValueSet("TIME_LIFT_UP01"				   , FDCValue[50]        );
		ILogValueSet("TIME_LIFT_UP01_DELAY"			   , FDCValue[51]        );
		ILogValueSet("TIME_LIFT_UP"					   , FDCValue[52]        );
		ILogValueSet("TIME_LIFT_DOWN01"				   , FDCValue[53]        );
		ILogValueSet("EFU_RPM01"                       , FDCValue[54]        );
		ILogValueSet("EFU_RPM02"                       , FDCValue[55]        );
		ILogValueSet("EFU_RPM03"                       , FDCValue[56]        );
		ILogValueSet("EFU_RPM04"                       , FDCValue[57]        );
		ILogValueSet("EFU_RPM05"                       , FDCValue[58]        );
		ILogValueSet("EFU_RPM06"                       , FDCValue[59]        );
		ILogValueSet("EFU_RPM07"                       , FDCValue[60]        );
		ILogValueSet("EFU_RPM08"                       , FDCValue[61]        );
		ILogValueSet("EFU_RPM09"                       , FDCValue[62]        );
		ILogValueSet("EFU_RPM10"                       , FDCValue[63]        );
		ILogValueSet("EFU_RPM11"                       , FDCValue[64]        );
		ILogValueSet("EFU_RPM12"                       , FDCValue[65]        );
		ILogValueSet("EFU_RPM13"                       , FDCValue[66]        );
		ILogValueSet("EFU_RPM14"                       , FDCValue[67]        );
		ILogValueSet("EFU_RPM15"                       , FDCValue[68]        );
		ILogValueSet("EFU_RPM16"                       , FDCValue[69]        );
		ILogValueSet("SW_TESTER_VER"				   , FDCValue[70]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_01"       , FDCValue[71]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_02"       , FDCValue[72]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_03"       , FDCValue[73]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_04"       , FDCValue[74]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_05"       , FDCValue[75]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_06"       , FDCValue[76]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_07"       , FDCValue[77]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_08"       , FDCValue[78]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_09"       , FDCValue[79]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_10"       , FDCValue[80]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_11"       , FDCValue[81]        );
		ILogValueSet("SG_IONIZER_10KEV_STATE_12"       , FDCValue[82]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_01"      , FDCValue[83]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_02"      , FDCValue[84]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_03"      , FDCValue[85]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_04"      , FDCValue[86]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_05"      , FDCValue[87]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_06"      , FDCValue[88]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_07"      , FDCValue[89]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_08"      , FDCValue[90]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_09"      , FDCValue[91]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_10"      , FDCValue[92]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_11"      , FDCValue[93]        );
		ILogValueSet("SG_IONIZER_10KEV_TURNON_12"      , FDCValue[94]        );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_01"	   , FDCValue[95]        );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_02"	   , FDCValue[96]        );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_03"	   , FDCValue[97]        );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_04"	   , FDCValue[98]        );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_05"	   , FDCValue[99]        );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_06"	   , FDCValue[100]       );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_07"	   , FDCValue[101]       );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_08"	   , FDCValue[102]       );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_09"	   , FDCValue[103]       );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_10"	   , FDCValue[104]       );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_11"	   , FDCValue[105]       );
		ILogValueSet("SG_IONIZER_10KEV_LIFETIME_12"	   , FDCValue[106]       );
		ILogValueSet("STATE_ADD_DATA_TESTER"		   , FDCValue[107]       );
		ILogValueSet("GANTRY01_LOAD_FACTOR01"		   , FDCValue[108]       );
		ILogValueSet("GANTRY01_LOAD_FACTOR02"		   , FDCValue[109]       );
		ILogValueSet("GANTRY01_LOAD_FACTOR01_HEAD01"   , FDCValue[110]       );
		ILogValueSet("GANTRY01_LOAD_FACTOR02_HEAD02"   , FDCValue[111]       );
		ILogValueSet("GANTRY02_LOAD_FACTOR01"		   , FDCValue[112]       );
		ILogValueSet("GANTRY02_LOAD_FACTOR02"		   , FDCValue[113]       );
		ILogValueSet("GANTRY02_LOAD_FACTOR01_HEAD01"   , FDCValue[114]       );
		ILogValueSet("GANTRY02_LOAD_FACTOR02_HEAD02"   , FDCValue[115]       );
		ILogValueSet("TIME_ALGN_CLAMP01_UP_DOWN"       , FDCValue[116]       );
		ILogValueSet("TIME_ALGN_CLAMP02_UP_DOWN"       , FDCValue[117]       );
		ILogValueSet("TIME_ALGN_CLAMP03_UP_DOWN"       , FDCValue[118]       );
		ILogValueSet("TIME_ALGN_CLAMP04_UP_DOWN"       , FDCValue[119]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP01_UP_DOWN"  , FDCValue[120]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP02_UP_DOWN"  , FDCValue[121]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP03_UP_DOWN"  , FDCValue[122]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP04_UP_DOWN"  , FDCValue[123]       );
		ILogValueSet("TIME_GUIDE_CLAMP01_UP_DOWN"      , FDCValue[124]       );
		ILogValueSet("TIME_GUIDE_CLAMP02_UP_DOWN"      , FDCValue[125]       );
		ILogValueSet("TIME_GUIDE_CLAMP03_UP_DOWN"      , FDCValue[126]       );
		ILogValueSet("TIME_GUIDE_CLAMP04_UP_DOWN"      , FDCValue[127]       );
		ILogValueSet("TIME_OCTA_GUIDE_CLAMP01_UP_DOWN" , FDCValue[128]       );
		ILogValueSet("TIME_OCTA_GUIDE_CLAMP02_UP_DOWN" , FDCValue[129]       );
		ILogValueSet("TIME_ALGN_CLAMP01_PUSH"          , FDCValue[130]       );
		ILogValueSet("TIME_ALGN_CLAMP02_PUSH"          , FDCValue[131]       );
		ILogValueSet("TIME_ALGN_CLAMP03_PUSH"          , FDCValue[132]       );
		ILogValueSet("TIME_ALGN_CLAMP04_PUSH"          , FDCValue[133]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP01_PUSH"	   , FDCValue[134]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP02_PUSH"	   , FDCValue[135]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP03_PUSH"	   , FDCValue[136]       );
		ILogValueSet("TIME_OCTA_ALGN_CLAMP04_PUSH"	   , FDCValue[137]       );
		ILogValueSet("TIME_GUIDE_CLAMP01_PUSH"		   , FDCValue[138]       );
		ILogValueSet("TIME_GUIDE_CLAMP02_PUSH"		   , FDCValue[139]       );
		ILogValueSet("TIME_GUIDE_CLAMP03_PUSH"		   , FDCValue[140]       );
		ILogValueSet("TIME_GUIDE_CLAMP04_PUSH"		   , FDCValue[141]       );
		ILogValueSet("TIME_OCTA_GUIDE_CLAMP01_PUSH"    , FDCValue[142]       );
		ILogValueSet("TIME_OCTA_GUIDE_CLAMP02_PUSH"	   , FDCValue[143]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT01_VS"      , FDCValue[144]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT02_VS"      , FDCValue[145]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT03_VS"      , FDCValue[146]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT04_VS"      , FDCValue[147]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT05_VS"      , FDCValue[148]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT06_VS"      , FDCValue[149]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT01_IS"      , FDCValue[150]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT02_IS"      , FDCValue[151]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT03_IS"      , FDCValue[152]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT04_IS"      , FDCValue[153]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT05_IS"      , FDCValue[154]       );
		ILogValueSet("C_SOURCE_MEASURE_UNIT06_IS"      , FDCValue[155]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT01_VS"      , FDCValue[156]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT02_VS"      , FDCValue[157]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT03_VS"      , FDCValue[158]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT04_VS"      , FDCValue[159]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT05_VS"      , FDCValue[160]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT06_VS"      , FDCValue[161]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT01_IS"      , FDCValue[162]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT02_IS"      , FDCValue[163]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT03_IS"      , FDCValue[164]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT04_IS"      , FDCValue[165]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT05_IS"      , FDCValue[166]       );
		ILogValueSet("D_SOURCE_MEASURE_UNIT06_IS"      , FDCValue[167]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT01_VS"      , FDCValue[168]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT02_VS"      , FDCValue[169]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT03_VS"      , FDCValue[170]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT04_VS"      , FDCValue[171]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT05_VS"      , FDCValue[172]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT06_VS"      , FDCValue[173]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT01_IS"      , FDCValue[174]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT02_IS"      , FDCValue[175]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT03_IS"      , FDCValue[176]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT04_IS"      , FDCValue[177]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT05_IS"      , FDCValue[178]       );
		ILogValueSet("A_SOURCE_MEASURE_UNIT06_IS"      , FDCValue[179]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT01_VS"      , FDCValue[180]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT02_VS"      , FDCValue[181]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT03_VS"      , FDCValue[182]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT04_VS"      , FDCValue[183]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT05_VS"      , FDCValue[184]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT06_VS"      , FDCValue[185]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT01_IS"      , FDCValue[186]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT02_IS"      , FDCValue[187]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT03_IS"      , FDCValue[188]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT04_IS"      , FDCValue[189]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT05_IS"      , FDCValue[190]       );
		ILogValueSet("B_SOURCE_MEASURE_UNIT06_IS"      , FDCValue[191]       );
		ILogValueSet("HEAD01_PIN01_LEAKAGE"            , FDCValue[192]       );
		ILogValueSet("HEAD01_PIN02_LEAKAGE"            , FDCValue[193]       );
		ILogValueSet("HEAD01_PIN03_LEAKAGE"            , FDCValue[194]       );
		ILogValueSet("HEAD01_PIN04_LEAKAGE"            , FDCValue[195]       );
		ILogValueSet("HEAD01_PIN05_LEAKAGE"            , FDCValue[196]       );
		ILogValueSet("HEAD01_PIN06_LEAKAGE"            , FDCValue[197]       );
		ILogValueSet("HEAD01_PIN07_LEAKAGE"            , FDCValue[198]       );
		ILogValueSet("HEAD01_PIN08_LEAKAGE"            , FDCValue[199]       );
		ILogValueSet("HEAD01_PIN09_LEAKAGE"            , FDCValue[200]       );
		ILogValueSet("HEAD01_PIN10_LEAKAGE"            , FDCValue[201]       );
		ILogValueSet("HEAD01_PIN11_LEAKAGE"            , FDCValue[202]       );
		ILogValueSet("HEAD01_PIN12_LEAKAGE"            , FDCValue[203]       );
		ILogValueSet("HEAD02_PIN01_LEAKAGE"            , FDCValue[204]       );
		ILogValueSet("HEAD02_PIN02_LEAKAGE"            , FDCValue[205]       );
		ILogValueSet("HEAD02_PIN03_LEAKAGE"            , FDCValue[206]       );
		ILogValueSet("HEAD02_PIN04_LEAKAGE"            , FDCValue[207]       );
		ILogValueSet("HEAD02_PIN05_LEAKAGE"            , FDCValue[208]       );
		ILogValueSet("HEAD02_PIN06_LEAKAGE"            , FDCValue[209]       );
		ILogValueSet("HEAD02_PIN07_LEAKAGE"            , FDCValue[210]       );
		ILogValueSet("HEAD02_PIN08_LEAKAGE"            , FDCValue[211]       );
		ILogValueSet("HEAD02_PIN09_LEAKAGE"            , FDCValue[212]       );
		ILogValueSet("HEAD02_PIN10_LEAKAGE"            , FDCValue[213]       );
		ILogValueSet("HEAD02_PIN11_LEAKAGE"            , FDCValue[214]       );
		ILogValueSet("HEAD02_PIN12_LEAKAGE"            , FDCValue[215]       );
		ILogValueSet("HEAD03_PIN01_LEAKAGE"            , FDCValue[216]       );
		ILogValueSet("HEAD03_PIN02_LEAKAGE"            , FDCValue[217]       );
		ILogValueSet("HEAD03_PIN03_LEAKAGE"            , FDCValue[218]       );
		ILogValueSet("HEAD03_PIN04_LEAKAGE"            , FDCValue[219]       );
		ILogValueSet("HEAD03_PIN05_LEAKAGE"            , FDCValue[220]       );
		ILogValueSet("HEAD03_PIN06_LEAKAGE"            , FDCValue[221]       );
		ILogValueSet("HEAD03_PIN07_LEAKAGE"            , FDCValue[222]       );
		ILogValueSet("HEAD03_PIN08_LEAKAGE"            , FDCValue[223]       );
		ILogValueSet("HEAD03_PIN09_LEAKAGE"            , FDCValue[224]       );
		ILogValueSet("HEAD03_PIN10_LEAKAGE"            , FDCValue[225]       );
		ILogValueSet("HEAD03_PIN11_LEAKAGE"            , FDCValue[226]       );
		ILogValueSet("HEAD03_PIN12_LEAKAGE"            , FDCValue[227]       );
		ILogValueSet("HEAD04_PIN01_LEAKAGE"            , FDCValue[228]       );
		ILogValueSet("HEAD04_PIN02_LEAKAGE"            , FDCValue[229]       );
		ILogValueSet("HEAD04_PIN03_LEAKAGE"            , FDCValue[230]       );
		ILogValueSet("HEAD04_PIN04_LEAKAGE"            , FDCValue[231]       );
		ILogValueSet("HEAD04_PIN05_LEAKAGE"            , FDCValue[232]       );
		ILogValueSet("HEAD04_PIN06_LEAKAGE"            , FDCValue[233]       );
		ILogValueSet("HEAD04_PIN07_LEAKAGE"            , FDCValue[234]       );
		ILogValueSet("HEAD04_PIN08_LEAKAGE"            , FDCValue[235]       );
		ILogValueSet("HEAD04_PIN09_LEAKAGE"            , FDCValue[236]       );
		ILogValueSet("HEAD04_PIN10_LEAKAGE"            , FDCValue[237]       );
		ILogValueSet("HEAD04_PIN11_LEAKAGE"            , FDCValue[238]       );
		ILogValueSet("HEAD04_PIN12_LEAKAGE"            , FDCValue[239]       );
		ILogValueSet("UPS1_MAIN_CIRCUIT_BREAKER_TRIP"  , FDCValue[240]       );
		ILogValueSet("GPS1_MAIN_CIRCUIT_BREAKER_TRIP"  , FDCValue[241]       );
		ILogValueSet("DCOL_ALARM"					   , FDCValue[242]       );
		ILogValueSet("FL_TOPLIGHT"                     , FDCValue[243]       );
		ILogValueSet("FR_TOPLIGHT"                     , FDCValue[244]       );
		ILogValueSet("RL_TOPLIGHT"                     , FDCValue[245]       );
		ILogValueSet("RR_TOPLIGHT"                     , FDCValue[246]       );
		ILogValueSet("FL_TEMP"                         , FDCValue[247]       );
		ILogValueSet("FR_TEMP"                         , FDCValue[248]       );
		ILogValueSet("RL_TEMP"                         , FDCValue[249]       );
		ILogValueSet("RR_TEMP"                         , FDCValue[250]       );
		ILogValueSet("FL_PRB_Z"                        , FDCValue[251]       );
		ILogValueSet("FR_PRB_Z"                        , FDCValue[252]       );
		ILogValueSet("RL_PRB_Z"                        , FDCValue[253]       );
		ILogValueSet("RR_PRB_Z"                        , FDCValue[254]       );
		ILogValueSet("PRESS_VAC_1"				   	   , FDCValue[255]       );
		ILogValueSet("PRESS_VAC_2"				       , FDCValue[256]       );
		ILogValueSet("PRESS_VAC_3"				       , FDCValue[257]       );
		ILogValueSet("PRESS_VAC_4"				       , FDCValue[258]       );
		ILogValueSet("CDA_1"					       , FDCValue[259]       );
		ILogValueSet("CDA_2"					       , FDCValue[260]       );
		ILogValueSet("HEAD01_PIN01_SCRAP_X"            , FDCValue[261]       );
		ILogValueSet("HEAD01_PIN01_SCRAP_Y"            , FDCValue[262]       );
		ILogValueSet("HEAD01_PIN02_SCRAP_X"            , FDCValue[263]       );
		ILogValueSet("HEAD01_PIN02_SCRAP_Y"            , FDCValue[264]       );
		ILogValueSet("HEAD01_PIN03_SCRAP_X"            , FDCValue[265]       );
		ILogValueSet("HEAD01_PIN03_SCRAP_Y"            , FDCValue[266]       );
		ILogValueSet("HEAD01_PIN04_SCRAP_X"            , FDCValue[267]       );
		ILogValueSet("HEAD01_PIN04_SCRAP_Y"            , FDCValue[268]       );
		ILogValueSet("HEAD01_PIN05_SCRAP_X"            , FDCValue[269]       );
		ILogValueSet("HEAD01_PIN05_SCRAP_Y"            , FDCValue[270]       );
		ILogValueSet("HEAD01_PIN06_SCRAP_X"            , FDCValue[271]       );
		ILogValueSet("HEAD01_PIN06_SCRAP_Y"            , FDCValue[272]       );
		ILogValueSet("HEAD01_PIN07_SCRAP_X"            , FDCValue[273]       );
		ILogValueSet("HEAD01_PIN07_SCRAP_Y"            , FDCValue[274]       );
		ILogValueSet("HEAD01_PIN08_SCRAP_X"            , FDCValue[275]       );
		ILogValueSet("HEAD01_PIN08_SCRAP_Y"            , FDCValue[276]       );
		ILogValueSet("HEAD01_PIN09_SCRAP_X"            , FDCValue[277]       );
		ILogValueSet("HEAD01_PIN09_SCRAP_Y"            , FDCValue[278]       );
		ILogValueSet("HEAD01_PIN10_SCRAP_X"            , FDCValue[279]       );
		ILogValueSet("HEAD01_PIN10_SCRAP_Y"            , FDCValue[280]       );
		ILogValueSet("HEAD01_PIN11_SCRAP_X"            , FDCValue[281]       );
		ILogValueSet("HEAD01_PIN11_SCRAP_Y"            , FDCValue[282]       );
		ILogValueSet("HEAD01_PIN12_SCRAP_X"            , FDCValue[283]       );
		ILogValueSet("HEAD01_PIN12_SCRAP_Y"            , FDCValue[284]       );
		ILogValueSet("HEAD02_PIN01_SCRAP_X"            , FDCValue[285]       );
		ILogValueSet("HEAD02_PIN01_SCRAP_Y"            , FDCValue[286]       );
		ILogValueSet("HEAD02_PIN02_SCRAP_X"            , FDCValue[287]       );
		ILogValueSet("HEAD02_PIN02_SCRAP_Y"            , FDCValue[288]       );
		ILogValueSet("HEAD02_PIN03_SCRAP_X"            , FDCValue[289]       );
		ILogValueSet("HEAD02_PIN03_SCRAP_Y"            , FDCValue[290]       );
		ILogValueSet("HEAD02_PIN04_SCRAP_X"            , FDCValue[291]       );
		ILogValueSet("HEAD02_PIN04_SCRAP_Y"            , FDCValue[292]       );
		ILogValueSet("HEAD02_PIN05_SCRAP_X"            , FDCValue[293]       );
		ILogValueSet("HEAD02_PIN05_SCRAP_Y"            , FDCValue[294]       );
		ILogValueSet("HEAD02_PIN06_SCRAP_X"            , FDCValue[295]       );
		ILogValueSet("HEAD02_PIN06_SCRAP_Y"            , FDCValue[296]       );
		ILogValueSet("HEAD02_PIN07_SCRAP_X"            , FDCValue[297]       );
		ILogValueSet("HEAD02_PIN07_SCRAP_Y"            , FDCValue[298]       );
		ILogValueSet("HEAD02_PIN08_SCRAP_X"            , FDCValue[299]       );
		ILogValueSet("HEAD02_PIN08_SCRAP_Y"            , FDCValue[300]       );
		ILogValueSet("HEAD02_PIN09_SCRAP_X"            , FDCValue[301]       );
		ILogValueSet("HEAD02_PIN09_SCRAP_Y"            , FDCValue[302]       );
		ILogValueSet("HEAD02_PIN10_SCRAP_X"            , FDCValue[303]       );
		ILogValueSet("HEAD02_PIN10_SCRAP_Y"            , FDCValue[304]       );
		ILogValueSet("HEAD02_PIN11_SCRAP_X"            , FDCValue[305]       );
		ILogValueSet("HEAD02_PIN11_SCRAP_Y"            , FDCValue[306]       );
		ILogValueSet("HEAD02_PIN12_SCRAP_X"            , FDCValue[307]       );
		ILogValueSet("HEAD02_PIN12_SCRAP_Y"            , FDCValue[308]       );
		ILogValueSet("HEAD03_PIN01_SCRAP_X"            , FDCValue[309]       );
		ILogValueSet("HEAD03_PIN01_SCRAP_Y"            , FDCValue[310]       );
		ILogValueSet("HEAD03_PIN02_SCRAP_X"            , FDCValue[311]       );
		ILogValueSet("HEAD03_PIN02_SCRAP_Y"            , FDCValue[312]       );
		ILogValueSet("HEAD03_PIN03_SCRAP_X"            , FDCValue[313]       );
		ILogValueSet("HEAD03_PIN03_SCRAP_Y"            , FDCValue[314]       );
		ILogValueSet("HEAD03_PIN04_SCRAP_X"            , FDCValue[315]       );
		ILogValueSet("HEAD03_PIN04_SCRAP_Y"            , FDCValue[316]       );
		ILogValueSet("HEAD03_PIN05_SCRAP_X"            , FDCValue[317]       );
		ILogValueSet("HEAD03_PIN05_SCRAP_Y"            , FDCValue[318]       );
		ILogValueSet("HEAD03_PIN06_SCRAP_X"            , FDCValue[319]       );
		ILogValueSet("HEAD03_PIN06_SCRAP_Y"            , FDCValue[320]       );
		ILogValueSet("HEAD03_PIN07_SCRAP_X"            , FDCValue[321]       );
		ILogValueSet("HEAD03_PIN07_SCRAP_Y"            , FDCValue[322]       );
		ILogValueSet("HEAD03_PIN08_SCRAP_X"            , FDCValue[323]       );
		ILogValueSet("HEAD03_PIN08_SCRAP_Y"            , FDCValue[324]       );
		ILogValueSet("HEAD03_PIN09_SCRAP_X"            , FDCValue[325]       );
		ILogValueSet("HEAD03_PIN09_SCRAP_Y"            , FDCValue[326]       );
		ILogValueSet("HEAD03_PIN10_SCRAP_X"            , FDCValue[327]       );
		ILogValueSet("HEAD03_PIN10_SCRAP_Y"            , FDCValue[328]       );
		ILogValueSet("HEAD03_PIN11_SCRAP_X"            , FDCValue[329]       );
		ILogValueSet("HEAD03_PIN11_SCRAP_Y"            , FDCValue[330]       );
		ILogValueSet("HEAD03_PIN12_SCRAP_X"            , FDCValue[331]       );
		ILogValueSet("HEAD03_PIN12_SCRAP_Y"            , FDCValue[332]       );
		ILogValueSet("HEAD04_PIN01_SCRAP_X"            , FDCValue[333]       );
		ILogValueSet("HEAD04_PIN01_SCRAP_Y"            , FDCValue[334]       );
		ILogValueSet("HEAD04_PIN02_SCRAP_X"            , FDCValue[335]       );
		ILogValueSet("HEAD04_PIN02_SCRAP_Y"            , FDCValue[336]       );
		ILogValueSet("HEAD04_PIN03_SCRAP_X"            , FDCValue[337]       );
		ILogValueSet("HEAD04_PIN03_SCRAP_Y"            , FDCValue[338]       );
		ILogValueSet("HEAD04_PIN04_SCRAP_X"            , FDCValue[339]       );
		ILogValueSet("HEAD04_PIN04_SCRAP_Y"            , FDCValue[340]       );
		ILogValueSet("HEAD04_PIN05_SCRAP_X"            , FDCValue[341]       );
		ILogValueSet("HEAD04_PIN05_SCRAP_Y"            , FDCValue[342]       );
		ILogValueSet("HEAD04_PIN06_SCRAP_X"            , FDCValue[343]       );
		ILogValueSet("HEAD04_PIN06_SCRAP_Y"            , FDCValue[344]       );
		ILogValueSet("HEAD04_PIN07_SCRAP_X"            , FDCValue[345]       );
		ILogValueSet("HEAD04_PIN07_SCRAP_Y"            , FDCValue[346]       );
		ILogValueSet("HEAD04_PIN08_SCRAP_X"            , FDCValue[347]       );
		ILogValueSet("HEAD04_PIN08_SCRAP_Y"            , FDCValue[348]       );
		ILogValueSet("HEAD04_PIN09_SCRAP_X"            , FDCValue[349]       );
		ILogValueSet("HEAD04_PIN09_SCRAP_Y"            , FDCValue[350]       );
		ILogValueSet("HEAD04_PIN10_SCRAP_X"            , FDCValue[351]       );
		ILogValueSet("HEAD04_PIN10_SCRAP_Y"            , FDCValue[352]       );
		ILogValueSet("HEAD04_PIN11_SCRAP_X"            , FDCValue[353]       );
		ILogValueSet("HEAD04_PIN11_SCRAP_Y"            , FDCValue[354]       );
		ILogValueSet("HEAD04_PIN12_SCRAP_X"            , FDCValue[355]       );
		ILogValueSet("HEAD04_PIN12_SCRAP_Y"            , FDCValue[356]       );
		ILogValueSet("SG_ESVM1_VOLTAGE_A_PV"           , FDCValue[357]       );
		ILogValueSet("SG_ESVM1_VOLTAGE_A_AVG"          , FDCValue[358]       );
		ILogValueSet("SG_ESVM1_VOLTAGE_A_MIN"          , FDCValue[359]       );
		ILogValueSet("SG_ESVM1_VOLTAGE_A_MAX"          , FDCValue[360]       );
		ILogValueSet("SG_ESVM2_VOLTAGE_A_PV"           , FDCValue[361]       );
		ILogValueSet("SG_ESVM2_VOLTAGE_A_AVG"          , FDCValue[362]       );
		ILogValueSet("SG_ESVM2_VOLTAGE_A_MIN"          , FDCValue[363]       );
		ILogValueSet("SG_ESVM2_VOLTAGE_A_MAX"          , FDCValue[364]       );
		ILogValueSet("N01_T_PW"            			   , FDCValue[365]       );
		ILogValueSet("N01_I_PW"              		   , FDCValue[366]       );
		ILogValueSet("N01_R_VOL"             		   , FDCValue[367]       );
		ILogValueSet("N01_T_VOL"             		   , FDCValue[368]       );
		ILogValueSet("N01_R_CUR"             		   , FDCValue[369]       );
		ILogValueSet("N01_T_CUR"             		   , FDCValue[370]       );
		ILogValueSet("N01_R_LCUR"            		   , FDCValue[371]       );
		ILogValueSet("AcraP3_R_VOL_THD"            	   , FDCValue[372]       );
		ILogValueSet("AcraP3_I_VOL_THD"            	   , FDCValue[373]       );
		ILogValueSet("AcraP3_T_VOL_THD"            	   , FDCValue[374]       );
		ILogValueSet("AcraP3_R_CUR_TDD"            	   , FDCValue[375]       );
		ILogValueSet("AcraP3_I_CUR_TDD"            	   , FDCValue[376]       );
		ILogValueSet("AcraP3_T_CUR_TDD"            	   , FDCValue[377]       );
		ILogValueSet("N02_T_PW"              		   , FDCValue[378]       );
		ILogValueSet("N02_I_PW"              		   , FDCValue[379]       );
		ILogValueSet("N02_R_VOL"             		   , FDCValue[380]       );
		ILogValueSet("N02_R_CUR"             		   , FDCValue[381]       );
		ILogValueSet("N02_R_LCUR"            		   , FDCValue[382]       );
		ILogValueSet("AcraP1_R_VOL_THD"            	   , FDCValue[383]       );
		ILogValueSet("AcraP1_R_CUR_TDD"            	   , FDCValue[384]       );
	}

	dmMCC->CrMcc->Leave();
}
//---------------------------------------------------------------------------
// JJangse 15.02.25 : MCC관련 작업
void TdmMCC::MCCItemCountInit()
{
	for(int a=0; a<MAX_ITEM1; a++)
	{
		s_MCC.MCC_Item_Cnt[a] = 1;
	}
}
//---------------------------------------------------------------------------


