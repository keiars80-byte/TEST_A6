//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevPinPressure.h"
#include "ufrmPinPressure.h"
#include "uLogCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TDevPinPressure::TDevPinPressure()
{
	mName = "PinPressure";
	m_strTemp = "";
	// CmdName(Command Name) 정리

	// GET_VOLTAGE : 출력 VOLTAGE 반환
	for(int a = 0; a < 2; ++a)
	{
		for(int b = 0; b < 1; ++b)
		{
			VALUE_PinPressure_V[a][b] = 0;
			STATUS_PinPressure[a][b]  = stsNone;
		}
    }
	m_PressureValue = "";
}
__fastcall TDevPinPressure::~TDevPinPressure()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevPinPressure::MakeMsg(S_COMM_DATA *Data)
{
	// 2021.09.28 EDIT BY OHBONG
//	Data->cMsg_Flag = false;

	AnsiString Msg = "";
	AnsiString Msg1 = "";
	//ASCII
	if( Data->CmdName == "Zero_Reset" )
	{
		//char(0x00);    Msg = Msg + CR+LF;

//		Msg = Msg + STX+ "1" +"f"+ "1" + "0" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x66 + (char)0x31 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
			Msg = Msg + STX+ (char)0x32 + (char)0x66 + (char)0x31 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

	if( Data->CmdName == "Current_weight" )
	{
		//char(0x00);    Msg = Msg + CR+LF;

//		Msg = Msg + STX+ "1" +"f"+ "2" + "0" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x66 + (char)0x32 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
			Msg = Msg + STX+ (char)0x32 + (char)0x66 + (char)0x32 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
        }
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

	if( Data->CmdName == "Cali_start_zero" )
	{
		//char(0x00);    Msg = Msg + CR+LF;

//		Msg = Msg + STX+ "1" +"f"+ "3" + "0" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x66 + (char)0x34 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
			Msg = Msg + STX+ (char)0x32 + (char)0x66 + (char)0x34 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

	if( Data->CmdName == "Cali_Basis_Weight" )
	{
		//char(0x00);    Msg = Msg + CR+LF;

//		Msg = Msg + STX+ "1" +"f"+ "4" + "d" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x66 + (char)0x34 + (char)0x64 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
			Msg = Msg + STX+ (char)0x32 + (char)0x66 + (char)0x34 + (char)0x64 + (char)0x00 + ETX + CR+ LF;;
		}
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

	if( Data->CmdName == "Weighing_Start" )
	{
		//char(0x00);    Msg = Msg + CR+LF;
		m_PressureValue = "";
//		Msg = Msg + STX+ "1" +"e"+ "1" + "0" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x65 + (char)0x31 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
			Msg = Msg + STX+ (char)0x32 + (char)0x65 + (char)0x31 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
        }
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

	if( Data->CmdName == "Weighing_Stop" )
	{
		//char(0x00);    Msg = Msg + CR+LF;

//		Msg = Msg + STX+ "1" +"e"+ "2" + "0" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x65 + (char)0x32 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
			Msg = Msg + STX+ (char)0x32 + (char)0x65 + (char)0x32 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

	if( Data->CmdName == "Weighing_Result" )
	{
		//char(0x00);    Msg = Msg + CR+LF;

//		Msg = Msg + STX+ "1" +"e"+ "3" + "0" + "0" + ETX + CR+ LF;;
		if(Data->Address == 1)
		{
			Msg = Msg + STX+ (char)0x31 + (char)0x65 + (char)0x33 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
		}
		else if(Data->Address == 2)
		{
        	Msg = Msg + STX+ (char)0x32 + (char)0x65 + (char)0x33 + (char)0x00 + (char)0x00 + ETX + CR+ LF;;
        }
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

   // HEX .....
//	if( Data->CmdName == "6631" )
//	{
//		Data->cMsg_Flag = true;
//		unsigned char buf[10] = {0,};
// //		memcpy(buf,&tmp,4);
//		sprintf(Data->cMsg,"%c%c%c%c%c%c%c%c%c",STX,0x31,0x66,0x31,0x00,0x00,ETX,0x0D,0x0A);
//		Data->cMsg_Count = 9;
////		Msg = Msg + "023166310000030D0A";
////		Data->Msg = Msg;
//		Data->ReplyMsg = true;


	  ////		sSendData.sprintf("%c%s%c",STX,sSendData.c_str(),ETX);
//	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevPinPressure::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
    bool ret = false;

	String tmpData = "";
	int nStart = 0;
	int Count = 0;

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	TStringList *Recv_Data   = new TStringList;
	TStringList *Recv_Data_1 = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	//------------------------------------------------------------------

	try
	{
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
		{
			if( tmpData == NAK )
	    	{
				Set_Status(Data, stsBad);
				if( Recv_Data ) delete Recv_Data;
				if( Recv_Data_1 ) delete Recv_Data_1;
	    		return false;
	    	}
			else if( Data->CmdName == "Weighing_Start" )
			{
//				if( RecvMsg.Pos("OK") == 0 )
//				{
//					while( RecvMsg.Length() > 11 )
//					{
//						String tmpData = RecvMsg.SubString(1,11);
//						String Data1 = (tmpData.SubString(tmpData.Pos(STX)+4,3));
//						String Data2 = (tmpData.SubString(tmpData.Pos(STX)+7,2));
//						String Data = Data1 + "." + Data2;
//						m_PressureValue = m_PressureValue+ Data +",";
//						RecvMsg = RecvMsg.SubString(2,RecvMsg.Length());

//					}
//					LogEqp->AddLog("Weighing_Start:" + RecvMsg);
//				}
				AnsiString strFind = "";
				strFind =  strFind + STX+"1" + "f" + "2";   // Result Continue Weight Messure Data Command
				if( RecvMsg.Pos( strFind ) != 0 )
				{
					String tmpData = RecvMsg.SubString(1,11);
					String Data1 = (tmpData.SubString(tmpData.Pos(STX)+4,3));
					String Data2 = (tmpData.SubString(tmpData.Pos(STX)+7,2));
					String Data = Data1 + "." + Data2;

					m_PressureValue = m_PressureValue+ Data +",";
					RecvMsg = RecvMsg.SubString(2,RecvMsg.Length());

				}
			}
			else if( Data->CmdName == "Zero_Reset" )
			{
				LogEqp->AddLog("Zero_Reset:" + RecvMsg);
//				if( RecvMsg.Pos("OK") != 0 )
//				{
//					 LogEqp->AddLog("Zero_Reset:" + RecvMsg);
//				}
//				else
//				{
//					 LogEqp->AddLog("Zero_Reset:NG");
//				}
			}
			else if( Data->CmdName == "Current_weight" )
			{
				String Data1 = (RecvMsg.SubString(RecvMsg.Pos(STX)+4,3));
				String Data2 = (RecvMsg.SubString(RecvMsg.Pos(STX)+7,2));
				String Data = Data1 + "." + Data2;
				LogEqp->AddLog("Current_weight:" + RecvMsg);

			}
			else if ( Data->CmdName == "Cali_Basis_Weight" )
			{
				LogEqp->AddLog("Cali_Basis_Weight:" + RecvMsg);

			}
			else if ( Data->CmdName == "Weighing_Stop" )
			{
//				LogEqp->AddLog("Weighing_Stop:" + RecvMsg);
//				if( RecvMsg.Pos("OK") != 0 )
//				{
//					 LogEqp->AddLog("Weighing_Stop:" + RecvMsg);
//				}
//				else
//				{
//					 LogEqp->AddLog("Weighing_Stop:NG");
//				}
			}
			else if ( Data->CmdName == "Cali_start_zero" )
			{
				LogEqp->AddLog("Cali_start_zero:" + RecvMsg );//

			}

			ret = true;
		}
		return ret;
	}
	catch(...)
	{
		if( Recv_Data  ) delete Recv_Data;
		if( Recv_Data_1) delete Recv_Data_1;
		return false;
	}

//	if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
//	{
//		SendMessage(frmPinPressure->Handle,UM_PINPRESSURE_RETURN_MSG,0,(LPARAM)RecvMsg.c_str());
//		return true;
//	}
//
//
//	return false;


//	unsigned char chartmp;
//	chartmp=sCmd[iLength-1];
//	if(chartmp!=CR) return;

//	if(iLength!=58) return false;


//	{
//		sSub   = RecvMsg.SubString(i*iDataSize+2,iDataSize);
//		VALUE_PinPressure_V[Data->Address][i] = sSub;
//		STATUS_PinPressure[Data->Address][i] = stsGood;
//	}


}
//---------------------------------------------------------------------------

String TDevPinPressure::Get_Value(S_COMM_DATA *Data)
{
	String tmp;
	if( Data->CmdName == "Current_Weight" )
	{
		tmp = m_PressureValue;
	}

	return tmp;

}

E_COMM_STATUS TDevPinPressure::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_PinPressure[Data->Address][Data->Channel];
}

void TDevPinPressure::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_PinPressure[Data->Address][Data->Channel] = Status;
}
//---------------------------------------------------------------------------