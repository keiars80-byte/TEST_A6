//---------------------------------------------------------------------------


#pragma hdrstop

#include "uG9SPComm.h"

#include <memory>
#include <inifiles.hpp>   // INI Files
#include <DateUtils.hpp>

//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsG9SPComm* G9SPComm;

__fastcall TclsG9SPComm::TclsG9SPComm()
{
	ReadInfo();

	UDPClient = NULL;
	if(UDPClient == NULL)
	{
		UDPClient = new TpsmTminUDPClient(NULL);
	}

//	UDPClient->OnError 	= ClientError;         //TMP

	Init();
	Connect();

	UDPClient->OnData 	= ReceiveData;
}

__fastcall TclsG9SPComm::~TclsG9SPComm()
{
	UDPClient->Close();
	delete UDPClient;
}

void TclsG9SPComm::Connect()
{
	UDPClient->Host = m_Host;
	UDPClient->Port = m_Port;

	UDPClient->Close();
	UDPClient->Open();
}

void TclsG9SPComm::ReadInfo()
{
	String sFileName = "SPLC.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\SPLC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		m_Host = "192.168.250.1";
		m_Port = "9600";
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String Section = "INFO";

	m_Host  = IniFile->ReadString (Section , "HOST"  		  , "192.168.250.1");
	m_Port	= IniFile->ReadString (Section , "PORT"      	  , "9600");
}

void TclsG9SPComm::Request_LastModify()
{
	UDPClient->WriteBuffer(cmd_LastModify,D_CMD_LASTMODIFY_SIZE);// Write(sendmsg);
}

void __fastcall TclsG9SPComm::ReceiveData(TObject *Sender, int Socket)
{
	unsigned char tmp[28];
	UDPClient->ReadBuffer(tmp,28);

	String sdate = "", stime = "";

	sdate  = sdate  + IntToHex(tmp[27],2) + IntToHex(tmp[26],2);
	stime  = stime + IntToHex(tmp[25],2) + IntToHex(tmp[24],2) + IntToHex(tmp[23],2) + IntToHex(tmp[22],2);

	TDateTime tdate=0, ttime=0;
	tdate  = BaseDate + StrToInt("0x"+sdate);
//	ttime = ttime + StrToInt("0x"+stime) * (double)(System::Dateutils::OneMillisecond);
	ttime = ttime + StrToInt("0x"+stime) * (double)(1.157407E-08);

	String mdate = FormatDateTime("yyyy/mm/dd",tdate);
	String mtime = FormatDateTime("hh:nn:ss.zzz",ttime);

	LastModify_Date = mdate + " " + mtime;
}
//---------------------------------------------------------------------------

void TclsG9SPComm::Init()
{
	cmd_LastModify[0] = 0x80;
	cmd_LastModify[1] = 0x00;
	cmd_LastModify[2] = 0x02;
	cmd_LastModify[3] = 0x00;
	cmd_LastModify[4] = 0x01;
	cmd_LastModify[5] = 0x00;
	cmd_LastModify[6] = 0x00;
	cmd_LastModify[7] = 0x0a;
	cmd_LastModify[8] = 0x00;
	cmd_LastModify[9] = 0x00;
	cmd_LastModify[10] = 0x28;
	cmd_LastModify[11] = 0x01;
	cmd_LastModify[12] = 0x00;
	cmd_LastModify[13] = 0x0e;
	cmd_LastModify[14] = 0x00;
	cmd_LastModify[15] = 0x39;
	cmd_LastModify[16] = 0x00;
	cmd_LastModify[17] = 0x01;
	cmd_LastModify[18] = 0x1a;

	BaseDate = EncodeDateTime(1972, 1, 1, 0, 0, 0, 0);

	LastModify_Date = "";
}


