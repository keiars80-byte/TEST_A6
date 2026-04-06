//---------------------------------------------------------------------------

#ifndef clsMCCH
#define clsMCCH

#include <Classes.hpp>
#include <ExtCtrls.hpp>


#ifndef MAX_MCC_SIGNAL
#define MAX_MCC_SIGNAL 74
#endif

struct S_MCC_Msg
{
	String LogType;
	String Msg;
	String From;
	String To;
	String Type;
	int Addr;
	int size;
	int Bit;
	String Word;
	bool Start;
	bool End;
};

class TMCC
{

	private:

	DynamicArray<S_MCC_Msg> IndexMccMsg_T;
	DynamicArray<S_MCC_Msg> IndexMccMsg_I;

	int idx_t;

	void IndexMccMsg_Init();

	int SignalIndex[MAX_MCC_SIGNAL]; // MCC 총 비트 수
	String SignalName[MAX_MCC_SIGNAL]; // MCC 총 비트 수

	TDateTime StartTime;
	TDateTime UploadTime;

	TStringList *LogFile;

	TTimer *tmrMCCSignalCheck;
	void __fastcall MCCSignalCheck(TObject *Sender);
	void __fastcall MakeFile(TObject *Sender);

	int nowPort;
	int nowSlot;

	TDateTime ILogTime;

	void __fastcall Log(String msg);



	public:

	__fastcall TMCC();
	__fastcall ~TMCC();

	String __fastcall MakeLog(int module, String type, String msg);
	String __fastcall MakeActionLog(String actionName, String fP, String tP, int SE); // Action Log 와 Signal Log 를 같이 사용.
	String __fastcall MakeInfoLog(String paraName, int value);
	String __fastcall MakeErrorLog(int ONOFF, String alarmID, String alarmText); // Error Log 와 Warning Log 를 같이 사용.
	void __fastcall SaveLog(AnsiString log, String type, String module);
	String __fastcall MakeVLog(String actionName, String Data1, String Data2);


};
extern TMCC* MCC;
#endif
