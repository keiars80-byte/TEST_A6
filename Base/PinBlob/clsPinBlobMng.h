//---------------------------------------------------------------------------

#ifndef clsPinBlobMngH
#define clsPinBlobMngH
//---------------------------------------------------------------------------
#include <vcl.h>
#include "uCommon.h"

const String PinBlobPath = ExtractFilePath(Application->ExeName) + "ini\\PinBlobSearch.ini";
const int Max_PinCount = 12;

class TclsPinBlobMng
{
	public :
		TclsPinBlobMng();
		~TclsPinBlobMng();

		void Read();
		void Write();

		void BlobResultInit();
		void BlobResultLoad(String cmrname);

		bool RET_FL_BLOBRESULT;
		bool RET_FR_BLOBRESULT;
		bool RET_RL_BLOBRESULT;
		bool RET_RR_BLOBRESULT;

		S_BLOBRESULT_XY FL_OFFSET;
		S_BLOBRESULT_XY FR_OFFSET;
		S_BLOBRESULT_XY RL_OFFSET;
		S_BLOBRESULT_XY RR_OFFSET;

		double FLFR_Y_OFFSET;
		double RLRR_Y_OFFSET;

		int ContactCount_Now;

		bool BlobRun;

		void ContactSave();
		void ContactRead();

		void OffsetSave();
		void OffsetRead();

		void OffsetInit();

		bool OnlyLog;

		double MAX_OFFSET_X;
		double MAX_OFFSET_Y;

};
extern  TclsPinBlobMng* PinBlobMng;
#endif
