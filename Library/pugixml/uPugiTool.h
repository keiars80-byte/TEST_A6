//--------------------------------------------------------------------------- made by jk

#ifndef uPugiToolH
#define uPugiToolH
#include "pugixml.hpp"
#include <vcl.h>
#include <vector>
namespace pugi
{

	pugi::xml_node appendNodeRecursiveByPath(pugi::xml_node& node, const AnsiString& strTreeNodeName);
	//bool setXmlElementValue(pugi::xml_node& node, const AnsiString& value);

	bool getElementValueByPath(pugi::xml_node& node, const AnsiString& elementPath, AnsiString& value);
	bool setElementValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& value);
	bool setElementValueByPathIfExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& value);

	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, const AnsiString& value1);
	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, const AnsiString& att2, const AnsiString& value1, const AnsiString& value2);
	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, const AnsiString& value1, const AnsiString& value2, const AnsiString& value3);

	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, double value1, const AnsiString& fmt = "%.3f" );
	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, const AnsiString& att2, double value1, double value2, const AnsiString& fmt = "%.3f" );
	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, double value1, double value2, double value3, const AnsiString& fmt = "%.3f" );

	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, int value1);
	bool setAttributeValue(pugi::xml_node& node, const AnsiString& att1, const AnsiString& att2, int value1, int value2);

	bool setAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& value1);
    bool setAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& value1, const AnsiString& value2);
	bool setAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, const AnsiString& value1, const AnsiString& value2, const AnsiString& value3);

	bool setAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, int value1);
    bool setAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, int value1, int value2);
    bool setAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, int value1, int value2, int value3);

    bool setAttributeValueByPathIfNotExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& value1);
    bool setAttributeValueByPathIfNotExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& value1, const AnsiString& value2);
    bool setAttributeValueByPathIfNotExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, const AnsiString& value1, const AnsiString& value2, const AnsiString& value3);

    bool setAttributeValueByPathIfNotExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, int value1);
    bool setAttributeValueByPathIfNotExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, int value1, int value2);
    bool setAttributeValueByPathIfNotExist(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, int value1, int value2, int value3);

	void getAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, AnsiString& value1);
    void getAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, AnsiString& value1, AnsiString& value2);
    void getAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, AnsiString& value1, AnsiString& value2, AnsiString& value3);

    void getAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, int& value1);
    void getAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, int& value1, int& value2);
	void getAttributeValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, int& value1, int& value2, int& value3);

}
//---------------------------------------------------------------------------
#endif


