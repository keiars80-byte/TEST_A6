//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmIOBoardParent.h"

#include "uFrmIOBoard.h"
#include "uFrmIOControl.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmIOBoardParent *FrmIOBoardParent;
//---------------------------------------------------------------------------
__fastcall TFrmIOBoardParent::TFrmIOBoardParent(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoardParent::FormClose(TObject *Sender, TCloseAction &Action)
{
	TFrmIOBoard* Frm = NULL;
	String tmpName = "FrmIOBoardParent_";
	int    tmpLength = tmpName.Length();
	String BoardNo   = this->Name.SubString(tmpLength+1,this->Name.Length());

	String pnlName  = "pnlIOBoard_" + BoardNo;
	String frmName = "FrmIOBoard_" + BoardNo;

	int i = 0;
	while( i < FrmIOControl->ComponentCount )
	{
		if( frmName == FrmIOControl->Components[i]->Name )
		{
			Frm = (TFrmIOBoard*)FrmIOControl->Components[i];
			break;
		}
		i++;
	}

	if( Frm != NULL )
	{
		i = 0;
		while( i < FrmIOControl->ComponentCount )
		{
			if( pnlName == FrmIOControl->Components[i]->Name )
			{
				TPanel* Pnl = (TPanel*)FrmIOControl->Components[i];
				Frm->ManualDock(Pnl,Frm,alClient);
				Frm->Left = 0;
				Frm->Top  = 0;
				break;
			}
    		i++;
    	}
	}

	Action = caFree;
}
//---------------------------------------------------------------------------
