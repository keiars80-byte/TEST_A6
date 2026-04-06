//---------------------------------------------------------------------------

#ifndef uLogMngH
#define uLogMngH
//---------------------------------------------------------------------------
#include <vcl.h>
struct S_DAYINFO
{
	int Year;
	int Month;
	int Day;
};

const String LogPath = ExtractFilePath(Application->ExeName) + "\\ProberLog\\";

class TLogMng
{
	private :
		S_DAYINFO sDayInfo;

		void __fastcall LogCheckTimer(TObject *Sender);
	public :
		TLogMng();
		~TLogMng();
		int SaveDay;
		TTimer* LogCheck;

	void Analysis(TDateTime Time);
	void DeleteLog();

	TDateTime CheckCycle;


	void DeleteYear(String spath, bool all);
	void DeleteMonth(String spath,  bool all);
	void DeleteDay(String spath,  bool all);

	bool LogCheckStart;

};

extern TLogMng* LogMng;

#endif
