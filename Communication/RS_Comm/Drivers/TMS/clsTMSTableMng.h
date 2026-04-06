//---------------------------------------------------------------------------

#ifndef clsTMSTableMngH
#define clsTMSTableMngH
//---------------------------------------------------------------------------
#include <vector>

struct S_TMS_MAPTABLE
{
	String Address;
	String Channel;
	TStringList* Func;
	String PName;
	String Parameter;
	String Description;
	String SetRange;
	String Unit;
	String Default;
};

class TTmsMaptableMng
{
	private :
	public  :
		std::vector<S_TMS_MAPTABLE*> MapData;

	private :

    	void FileLoad(String path);
	public :

		TTmsMaptableMng();
		~TTmsMaptableMng();
		void Init();
		void Close();

		S_TMS_MAPTABLE* MAP_DATA(String channel, String cmd);
};
#endif
