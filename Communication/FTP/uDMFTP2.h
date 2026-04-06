//---------------------------------------------------------------------------

#ifndef uDMFTP2H
#define uDMFTP2H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <IdBaseComponent.hpp>
#include <IdComponent.hpp>
#include <IdExplicitTLSClientServerBase.hpp>
#include <IdFTP.hpp>
#include <IdGlobal.hpp>
#include <IdTCPClient.hpp>
#include <IdTCPConnection.hpp>
#include <memory>

//---------------------------------------------------------------------------
class TdmFTP2 : public TDataModule
{
__published:	// IDE-managed Components
	TIdFTP *idFTP;
	void __fastcall DataModuleCreate(TObject *Sender);
	void __fastcall DataModuleDestroy(TObject *Sender);
	void __fastcall idFTPAfterPut(TObject *Sender);


private:	// User declarations
	int miRetryCount; // FTP Connect Retry Count;
	String mSendDelay;
	TTimer* Timer;
	TStringList* DirSubList;
	String mVisionPath;
	String REMOTE_PATH;
	String SOURCE_PATH;//jeonjaehoon 20190503 : When FTP Upload, FTP_SA Pro. Source Path.
	String m_SOURCE_PATH;//jeonjaehoon 20190503 : When FTP Upload, FTP_SA Pro. Source Path.
	String m_SOURCE_FILENAME;

	String m_sUID;
	String m_sPW;
	String m_sPORT;
	String m_sHOST;
	String m_sEQP_ID;

	int m_iRETRY;
	int m_nCurrRetry;
	int	m_nFtpType;

	void FileUploadUsingFTP(String sSourcePath, String sTargetFileName);
	void FileUploadUsingNAS(String sSourcePath, String sTargetFileName);
	void FileUploadFTPA(String sSource, String sTarget);
	void FileUploadFTPB(String sSource, String sTarget);

	// JJangse 2019.03.12 : FTP Modify 1
	bool FTPConnectConfirm();
	void FileUploadFTPC(String sSource, String sTarget);
	//

	void __fastcall TimerFunc(TObject *Sender);

public:		// User declarations
	__fastcall TdmFTP2(TComponent* Owner);

	void FtpTestHub(int _nType, String sSource, String sTarget);

	bool USE;

	bool FTPConnect();
	void FTPDisConnect();

	void NASConnect();

	void FileUpload(String sSourcePath, String sTargetPath);
	void FileUpload_NAS(String spath, String tpath, String tfpath);

	std::unique_ptr <TStringList> SendFileList;
	int	   mInterval;
	int    mFailInterval;

	String mSendFileName;
	String GetNextSendFile();
	void DeleteSendList();

	void AddFTPSendFile(String sFileName, String tFileName);
	void AddFTPSendFile(String spath, String tpath, String tfpath);
	//String MakeTargetFilePath(String tfilename);
	String MakeTargetFilePath(String tFileName, String sType);
	String MakeSourceFilePath(String sFileName);

	void CreateSendListPath();

	void FTPUpload_Start();

	bool IsExistProcess(UnicodeString ProcessName);

	void DirCheckAndRename(String tpath);

};
//---------------------------------------------------------------------------
extern PACKAGE TdmFTP2* dmFTP2;
//---------------------------------------------------------------------------
#endif
