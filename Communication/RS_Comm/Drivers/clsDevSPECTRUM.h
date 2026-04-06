//---------------------------------------------------------------------------

#ifndef clsDevSPECTRUMH
#define clsDevSPECTRUMH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

struct S_SPECTRUM
{
	AnsiString WL;
	AnsiString MinENG;
	AnsiString MaxENG;
};

//---------------------------------------------------------------------------
class TDevSPECTRUM : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_SPEC;
		String		  VALUE_SPEC_PWL;  // Spectrum Present Wave Length
		String		  VALUE_SPEC_PENG; // Spectrum Present Energy
		String		  SPEC_STATE;      // Spectrum 동작 상태 ( RUN, NONE, STABLE )

		S_SPECTRUM    s_SPECTRUM[19];

		E_COMM_STATUS TDevSPECTRUM::Get_Status(S_COMM_DATA *Data);
		void 		  TDevSPECTRUM::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevSPECTRUM::Get_Value(S_COMM_DATA *Data);

		void          SaveToFile_WL();
		void          SaveToFile_MIN_ENG();
		void          SaveToFile_MAX_ENG();

	public :
		__fastcall TDevSPECTRUM();
		__fastcall ~TDevSPECTRUM();

		void __fastcall TDevSPECTRUM::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevSPECTRUM::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
