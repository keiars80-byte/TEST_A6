//---------------------------------------------------------------------------

#pragma hdrstop

#include "uPugiTool.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
namespace pugi
{
	pugi::xml_node appendNodeRecursiveByPath( xml_node& node, const AnsiString& strTreeNodeName )
	{
		std::vector<AnsiString> treeNodes;

		std::auto_ptr <TStringList > strList(new TStringList);
		strList->StrictDelimiter = true;
		strList->Delimiter       = '/';
		strList->DelimitedText = strTreeNodeName;

		pugi::xml_node subNode = node;

		for(int i = 0; i < strList->Count; ++i)
		{
			xml_node newNode = subNode.child(treeNodes[i].c_str());

			if(newNode.empty())
			{
				newNode = subNode.append_child(treeNodes[i].c_str());
			}

			subNode = newNode;
		}

		return subNode;
	}

	bool getElementValueByPath( pugi::xml_node& node, const AnsiString& elementPath, AnsiString& value )
	{
		pugi::xpath_node path;

		path = node.select_single_node(elementPath.c_str());

		if(path.node() == NULL) return false;

		if(path.node().empty())
		{
			appendNodeRecursiveByPath(node, elementPath);
			return false;
		}
		else
		{
			value = path.node().child_value();
		}

		return true;
	}

	bool setElementValueByPath(pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& value )
	{
		pugi::xpath_node path;
		pugi::xml_node firstChild;
		pugi::xml_node targetNode;

		path = node.select_single_node(elementPath.c_str());

		if(path.node().empty())
        {
            targetNode = appendNodeRecursiveByPath(node, elementPath);
        }
        else
        {
            targetNode = path.node();
        }

        firstChild = targetNode.first_child();

        if(!firstChild)
        {
            targetNode.append_child(pugi::node_pcdata).set_value(value.c_str());
        }
        else
        {
            firstChild.set_value(value.c_str());
        }

        return true;
    }

	bool setElementValueByPathIfExist( xml_node& node, const AnsiString& elementPath, const AnsiString& value )
    {
        pugi::xpath_node path;
        pugi::xml_node firstChild;
        pugi::xml_node targetNode;

        path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            return true;
        }
        else
        {
            targetNode = path.node();
		}

        firstChild = targetNode.first_child();

        if(!firstChild)
        {
            return true;
        }
        else
        {
			firstChild.set_value(value.c_str());
		}

        return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, const AnsiString& value1 )
    {
        if(node.attribute(att1.c_str()).set_value(value1.c_str()) == false)
        {
            node.append_attribute(att1.c_str()).set_value(value1.c_str());
        }

        return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, const AnsiString& att2, const AnsiString& value1, const AnsiString& value2 )
    {
        if(node.attribute(att1.c_str()).set_value(value1.c_str()) == false)
        {
            node.append_attribute(att1.c_str()).set_value(value1.c_str());
        }

        if(node.attribute(att2.c_str()).set_value(value2.c_str()) == false)
        {
            node.append_attribute(att2.c_str()).set_value(value2.c_str());
        }

        return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, const AnsiString& value1, const AnsiString& value2, const AnsiString& value3 )
    {
        if(node.attribute(att1.c_str()).set_value(value1.c_str()) == false)
        {
            node.append_attribute(att1.c_str()).set_value(value1.c_str());
        }

        if(node.attribute(att2.c_str()).set_value(value2.c_str()) == false)
        {
            node.append_attribute(att2.c_str()).set_value(value2.c_str());
        }

        if(node.attribute(att3.c_str()).set_value(value3.c_str()) == false)
        {
            node.append_attribute(att3.c_str()).set_value(value3.c_str());
        }

		return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, double value1, const AnsiString& fmt /*= "%.3f"*/ )
	{
		AnsiString str1;
		str1.sprintf("%s%s",fmt,FloatToStr(value1));
		if(node.attribute(att1.c_str()).set_value(str1.c_str()) == false)
		{
			node.append_attribute(att1.c_str()).set_value(str1.c_str());
		}

		return true;
	}

	bool setAttributeValue( xml_node& node, const AnsiString& att1, const AnsiString& att2, double value1, double value2, const AnsiString& fmt /*= "%.3f"*/ )
	{
		AnsiString str1;
		AnsiString str2;
		str1.sprintf("%s%s",fmt,FloatToStr(value1));
		str2.sprintf("%s%s",fmt,FloatToStr(value2));

        if(node.attribute(att1.c_str()).set_value(str1.c_str()) == false)
        {
            node.append_attribute(att1.c_str()).set_value(str1.c_str());
        }

        if(node.attribute(att2.c_str()).set_value(str2.c_str()) == false)
        {
            node.append_attribute(att2.c_str()).set_value(str2.c_str());
        }

        return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, double value1, double value2, double value3, const AnsiString& fmt /*= "%.3f"*/ )
	{
		AnsiString str1;
		AnsiString str2;
		AnsiString str3;
		str1.sprintf("%s%s",fmt,FloatToStr(value1));
		str2.sprintf("%s%s",fmt,FloatToStr(value2));
		str3.sprintf("%s%s",fmt,FloatToStr(value3));

        if(node.attribute(att1.c_str()).set_value(str1.c_str()) == false)
        {
            node.append_attribute(att1.c_str()).set_value(str1.c_str());
        }

        if(node.attribute(att2.c_str()).set_value(str2.c_str()) == false)
        {
            node.append_attribute(att2.c_str()).set_value(str2.c_str());
        }

        if(node.attribute(att3.c_str()).set_value(str3.c_str()) == false)
        {
            node.append_attribute(att3.c_str()).set_value(str3.c_str());
        }

        return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, int value1 )
    {
        if(node.attribute(att1.c_str()).set_value(value1) == false)
        {
            node.append_attribute(att1.c_str()).set_value(value1);
        }

        return true;
    }

    bool setAttributeValue( xml_node& node, const AnsiString& att1, const AnsiString& att2, int value1, int value2 )
    {
		if(node.attribute(att1.c_str()).set_value(value1) == false)
        {
            node.append_attribute(att1.c_str()).set_value(value1);
        }

        if(node.attribute(att2.c_str()).set_value(value2) == false)
        {
            node.append_attribute(att2.c_str()).set_value(value2);
        }

        return true;
    }

    bool setAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& value1 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1.c_str());
        }
        else
        {
            if(path.node().attribute(att1.c_str()).set_value(value1.c_str()) == false)
            {
                path.node().append_attribute(att1.c_str()).set_value(value1.c_str());
            }
        }

        return true;
    }

    bool setAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& value1, const AnsiString& value2 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1.c_str());
            newNode.append_attribute(att2.c_str()).set_value(value2.c_str());
        }
        else
        {
            if(path.node().attribute(att1.c_str()).set_value(value1.c_str()) == false)
            {
                path.node().append_attribute(att1.c_str()).set_value(value1.c_str());
            }

            if(path.node().attribute(att2.c_str()).set_value(value2.c_str()) == false)
            {
                path.node().append_attribute(att2.c_str()).set_value(value2.c_str());
            }
        }

        return true;
    }

	bool setAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, const AnsiString& value1, const AnsiString& value2, const AnsiString& value3 )
	{
		pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1.c_str());
            newNode.append_attribute(att2.c_str()).set_value(value2.c_str());
            newNode.append_attribute(att3.c_str()).set_value(value3.c_str());
        }
        else
        {
            if(path.node().attribute(att1.c_str()).set_value(value1.c_str()) == false)
            {
                path.node().append_attribute(att1.c_str()).set_value(value1.c_str());
            }

            if(path.node().attribute(att2.c_str()).set_value(value2.c_str()) == false)
            {
                path.node().append_attribute(att2.c_str()).set_value(value2.c_str());
            }

            if(path.node().attribute(att3.c_str()).set_value(value3.c_str()) == false)
            {
                path.node().append_attribute(att3.c_str()).set_value(value3.c_str());
            }
        }

		return true;
    }

    bool setAttributeValueByPathIfNotExist( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& value1)
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1.c_str());
        }
        else
        {
            if(path.node().attribute(att1.c_str()).empty())
            {
                path.node().append_attribute(att1.c_str()).set_value(value1.c_str());
            }
        }

        return true;
    }

    bool setAttributeValueByPathIfNotExist( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& value1, const AnsiString& value2)
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1.c_str());
            newNode.append_attribute(att2.c_str()).set_value(value2.c_str());
        }
        else
        {
            if(path.node().attribute(att1.c_str()).empty())
            {
                path.node().append_attribute(att1.c_str()).set_value(value1.c_str());
            }

            if(path.node().attribute(att2.c_str()).empty())
            {
                path.node().append_attribute(att2.c_str()).set_value(value2.c_str());
            }
        }

        return true;
    }

    bool setAttributeValueByPathIfNotExist( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, const AnsiString& value1, const AnsiString& value2, const AnsiString& value3 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1.c_str());
            newNode.append_attribute(att2.c_str()).set_value(value2.c_str());
            newNode.append_attribute(att3.c_str()).set_value(value3.c_str());
        }
        else
        {
            if(path.node().attribute(att1.c_str()).empty())
            {
                path.node().append_attribute(att1.c_str()).set_value(value1.c_str());
            }

            if(path.node().attribute(att2.c_str()).empty())
            {
                path.node().append_attribute(att2.c_str()).set_value(value2.c_str());
            }

            if(path.node().attribute(att3.c_str()).empty())
            {
                path.node().append_attribute(att3.c_str()).set_value(value3.c_str());
            }
        }

        return true;
    }

    bool setAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, int value1 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1);
        }
        else
        {
            if(path.node().attribute(att1.c_str()).set_value(value1) == false)
            {
                path.node().append_attribute(att1.c_str()).set_value(value1);
            }
        }

        return true;
    }

    bool setAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, int value1, int value2 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1);
            newNode.append_attribute(att2.c_str()).set_value(value2);
        }
        else
        {
            if(path.node().attribute(att1.c_str()).set_value(value1) == false)
            {
                path.node().append_attribute(att1.c_str()).set_value(value1);
            }

            if(path.node().attribute(att2.c_str()).set_value(value2) == false)
            {
                path.node().append_attribute(att2.c_str()).set_value(value2);
            }
        }

        return true;
    }

    bool setAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, int value1, int value2, int value3 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1);
            newNode.append_attribute(att2.c_str()).set_value(value2);
            newNode.append_attribute(att3.c_str()).set_value(value3);
        }
        else
        {
            if(path.node().attribute(att1.c_str()).set_value(value1) == false)
            {
                path.node().append_attribute(att1.c_str()).set_value(value1);
            }

            if(path.node().attribute(att2.c_str()).set_value(value2) == false)
            {
                path.node().append_attribute(att2.c_str()).set_value(value2);
            }

            if(path.node().attribute(att3.c_str()).set_value(value3) == false)
            {
                path.node().append_attribute(att3.c_str()).set_value(value3);
            }
        }

        return true;
    }

    bool setAttributeValueByPathIfNotExist( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, int value1)
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1);
        }
        else
        {
            if(path.node().attribute(att1.c_str()).empty())
            {
                path.node().append_attribute(att1.c_str()).set_value(value1);
            }
        }

        return true;
    }

    bool setAttributeValueByPathIfNotExist( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, int value1, int value2 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1);
            newNode.append_attribute(att2.c_str()).set_value(value2);
        }
        else
        {
            if(path.node().attribute(att1.c_str()).empty())
            {
                path.node().append_attribute(att1.c_str()).set_value(value1);
            }

            if(path.node().attribute(att2.c_str()).empty())
            {
                path.node().append_attribute(att2.c_str()).set_value(value2);
            }
        }

        return true;
    }

    bool setAttributeValueByPathIfNotExist( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, int value1, int value2, int value3 )
    {
        pugi::xpath_node path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            pugi::xml_node newNode = appendNodeRecursiveByPath(node, elementPath);

            newNode.append_attribute(att1.c_str()).set_value(value1);
            newNode.append_attribute(att2.c_str()).set_value(value2);
            newNode.append_attribute(att3.c_str()).set_value(value3);
        }
        else
        {
            if(path.node().attribute(att1.c_str()).empty())
            {
                path.node().append_attribute(att1.c_str()).set_value(value1);
            }

            if(path.node().attribute(att2.c_str()).empty())
            {
                path.node().append_attribute(att2.c_str()).set_value(value2);
            }

            if(path.node().attribute(att3.c_str()).empty())
            {
                path.node().append_attribute(att3.c_str()).set_value(value3);
            }
        }

        return true;
    }

	void getAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, AnsiString& value1 )
    {
        pugi::xpath_node path;

		path = node.select_single_node(elementPath.c_str());

		if(path.node().empty())
		{
            return;
        }

        value1 = path.node().attribute(att1.c_str()).as_string();
    }

	void getAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, AnsiString& value1, AnsiString& value2 )
	{
		pugi::xpath_node path;

		path = node.select_single_node(elementPath.c_str());

		if(path.node().empty())
		{
			return;
		}

		value1 = path.node().attribute(att1.c_str()).as_string();
		value2 = path.node().attribute(att2.c_str()).as_string();
	}

	void getAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, AnsiString& value1, AnsiString& value2, AnsiString& value3 )
	{
        pugi::xpath_node path;

        path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            return;
        }

        value1 = path.node().attribute(att1.c_str()).as_string();
        value2 = path.node().attribute(att2.c_str()).as_string();
        value3 = path.node().attribute(att3.c_str()).as_string();
    }

    void getAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, int& value1 )
    {
        pugi::xpath_node path;

        path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            return;
        }

        value1 = path.node().attribute(att1.c_str()).as_int();
    }


    void getAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, int& value1, int& value2 )
	{
        pugi::xpath_node path;

		path = node.select_single_node(elementPath.c_str());

		if(path.node().empty())
        {
            return;
        }

        value1 = path.node().attribute(att1.c_str()).as_int();
        value2 = path.node().attribute(att2.c_str()).as_int();
    }

	void getAttributeValueByPath( pugi::xml_node& node, const AnsiString& elementPath, const AnsiString& att1, const AnsiString& att2, const AnsiString& att3, int& value1, int& value2, int& value3 )
	{
        pugi::xpath_node path;

        path = node.select_single_node(elementPath.c_str());

        if(path.node().empty())
        {
            return;
        }

        value1 = path.node().attribute(att1.c_str()).as_int();
        value2 = path.node().attribute(att2.c_str()).as_int();
        value3 = path.node().attribute(att3.c_str()).as_int();
    }

}
