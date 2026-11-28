<?xml version="1.0"?><doc>
<members>
<member name="T:TiXmlBase" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="127">
TiXmlBase is a base class for every class in TinyXml.
	It does little except to establish that TinyXml classes
	can be printed and provide some utility functions.

	In XML, the document and elements can contain
	other elements and other types of nodes.

	@verbatim
	A Document can contain:	Element	(container or leaf)
							Comment (leaf)
							Unknown (leaf)
							Declaration( leaf )

	An Element can contain:	Element (container or leaf)
							Text	(leaf)
							Attributes (not on tree)
							Comment (leaf)
							Unknown (leaf)

	A Decleration contains: Attributes (not on tree)
	@endverbatim

</member>
<!-- Отмена неверно сформированного комментария XML-документа для члена "M:TiXmlBase.Print(_iobuf*,System.Int32)". -->
<member name="M:TiXmlBase.SetCondenseWhiteSpace(System.Boolean)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="166">
The world does not agree on whether white space should be kept or
		not. In order to make everyone happy, these global, static functions
		are provided to set whether or not TinyXml will condense all white space
		into a single space or not. The default is to condense. Note changing this
		values is not thread safe.

</member>
<member name="M:TiXmlBase.IsWhiteSpaceCondensed" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="174">
Return the current white space setting.
</member>
<member name="M:TiXmlBase.Row" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="177">
Return the position, in the original source file, of this node or attribute.
		The row and column are 1-based. (That is the first row and first column is
		1,1). If the returns values are 0 or less, then the parser does not have
		a row and column value.

		Generally, the row and column value will be set when the TiXmlDocument::Load(),
		TiXmlDocument::LoadFile(), or any TiXmlNode::Parse() is called. It will NOT be set
		when the DOM was created from operator&gt;&gt;.

		The values reflect the initial load. Once the DOM is modified programmatically
		(by adding or changing nodes and attributes) the new values will NOT update to
		reflect changes in the document.

		There is a minor performance cost to computing the row and column. Computation
		can be disabled if TiXmlDocument::SetTabSize() is called with 0 as the value.

		@sa TiXmlDocument::SetTabSize()

</member>
<member name="F:TiXmlBase.userData" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="337">
Field containing a generic user pointer
</member>
<member name="T:TiXmlNode" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="379">
The parent class for everything in the Document Object Model.
	(Except for attributes).
	Nodes have siblings, a parent, and children. A node can be
	in a document, or stand on its own. The type of a TiXmlNode
	can be queried, and it can be cast to its more defined type.

</member>
<member name="T:TiXmlNode.NodeType" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="424">
The types of XML nodes supported by TinyXml. (All the
			unsupported types are picked up by UNKNOWN.)

</member>
<member name="M:TiXmlNode.Value" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="440">
The meaning of 'value' changes for the specific type of
		TiXmlNode.
		@verbatim
		Document:	filename of the xml file
		Element:	name of the element
		Comment:	the comment text
		Unknown:	the tag contents
		Text:		the text string
		@endverbatim

		The subclasses will wrap this function.

</member>
<member name="M:TiXmlNode.SetValue(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="462">
Changes the value of the node. Defined as:
		@verbatim
		Document:	filename of the xml file
		Element:	name of the element
		Comment:	the comment text
		Unknown:	the tag contents
		Text:		the text string
		@endverbatim

</member>
<member name="M:TiXmlNode.Clear" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="478">
Delete all the children of this node. Does not affect 'this'.
</member>
<member name="M:TiXmlNode.Parent" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="481">
One step up the DOM.
</member>
<member name="M:TiXmlNode.IterateChildren(TiXmlNode!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="502">
An alternate way to walk the children of a node.
		One way to iterate over nodes is:
		@verbatim
			for( child = parent-&gt;FirstChild(); child; child = child-&gt;NextSibling() )
		@endverbatim

		IterateChildren does the same thing with the syntax:
		@verbatim
			child = 0;
			while( child = parent-&gt;IterateChildren( child ) )
		@endverbatim

		IterateChildren takes the previous child as input and finds
		the next one. If the previous child is null, it returns the
		first. IterateChildren will return null when done.

</member>
<member name="M:TiXmlNode.IterateChildren(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,TiXmlNode!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="521">
This flavor of IterateChildren searches for children with a particular 'value'
</member>
<member name="M:TiXmlNode.InsertEndChild(TiXmlNode!System.Runtime.CompilerServices.IsConst*!System.Runtime.CompilerServices.IsImplicitlyDereferenced)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="530">
Add a new node related to this. Adds a child past the LastChild.
		Returns a pointer to the new object or NULL if an error occured.

</member>
<member name="M:TiXmlNode.LinkEndChild(TiXmlNode*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="536">
Add a new node related to this. Adds a child past the LastChild.

		NOTE: the node to be added is passed by pointer, and will be
		henceforth owned (and deleted) by tinyXml. This method is efficient
		and avoids an extra copy, but should be used with care as it
		uses a different memory model than the other insert functions.

		@sa InsertEndChild

</member>
<member name="M:TiXmlNode.InsertBeforeChild(TiXmlNode*,TiXmlNode!System.Runtime.CompilerServices.IsConst*!System.Runtime.CompilerServices.IsImplicitlyDereferenced)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="547">
Add a new node related to this. Adds a child before the specified child.
		Returns a pointer to the new object or NULL if an error occured.

</member>
<member name="M:TiXmlNode.InsertAfterChild(TiXmlNode*,TiXmlNode!System.Runtime.CompilerServices.IsConst*!System.Runtime.CompilerServices.IsImplicitlyDereferenced)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="552">
Add a new node related to this. Adds a child after the specified child.
		Returns a pointer to the new object or NULL if an error occured.

</member>
<member name="M:TiXmlNode.ReplaceChild(TiXmlNode*,TiXmlNode!System.Runtime.CompilerServices.IsConst*!System.Runtime.CompilerServices.IsImplicitlyDereferenced)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="557">
Replace a child of this node.
		Returns a pointer to the new object or NULL if an error occured.

</member>
<member name="M:TiXmlNode.RemoveChild(TiXmlNode*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="562">
Delete a child of this node.
</member>
<member name="M:TiXmlNode.PreviousSibling" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="565">
Navigate to a sibling node.
</member>
<member name="M:TiXmlNode.PreviousSibling(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="569">
Navigate to a sibling node.
</member>
<member name="M:TiXmlNode.NextSibling" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="580">
Navigate to a sibling node.
</member>
<member name="M:TiXmlNode.NextSibling(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="584">
Navigate to a sibling node with the given 'value'.
</member>
<member name="M:TiXmlNode.NextSiblingElement" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="588">
Convenience function to get through elements.
		Calls NextSibling and ToElement. Will skip all non-Element
		nodes. Returns 0 if there is not another element.

</member>
<member name="M:TiXmlNode.NextSiblingElement(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="595">
Convenience function to get through elements.
		Calls NextSibling and ToElement. Will skip all non-Element
		nodes. Returns 0 if there is not another element.

</member>
<member name="M:TiXmlNode.FirstChildElement" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="607">
Convenience function to get through elements.
</member>
<member name="M:TiXmlNode.FirstChildElement(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="611">
Convenience function to get through elements.
</member>
<member name="M:TiXmlNode.Type" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="620">
Query the type (as an enumerated value, above) of this node.
		The possible types are: DOCUMENT, ELEMENT, COMMENT,
								UNKNOWN, TEXT, and DECLARATION.

</member>
<member name="M:TiXmlNode.GetDocument" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="626">
Return a pointer to the Document this node lives in.
		Returns null if not in a document.

</member>
<member name="M:TiXmlNode.NoChildren" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="632">
Returns true if this node has no children.
</member>
<member name="M:TiXmlNode.Clone" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="649">
Create an exact duplicate of this node and return it. The memory must be deleted
		by the caller. 

</member>
<member name="T:TiXmlAttribute" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="686">
An attribute is a name-value pair. Elements have an arbitrary
	number of attributes, each with a unique name.

	@note The attributes are not TiXmlNodes, since they are not
		  part of the tinyXML document object model. There are other
		  suggested ways to look at this problem.

</member>
<member name="M:TiXmlAttribute.#ctor" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="698">
Construct an empty attribute.
</member>
<member name="M:TiXmlAttribute.#ctor(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="716">
Construct an attribute with a name and value.
</member>
<member name="M:TiXmlAttribute.QueryIntValue(System.Int32*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="733">
QueryIntValue examines the value string. It is an alternative to the
		IntValue() method with richer error checking.
		If the value is an integer, it is stored in 'value' and 
		the call returns TIXML_SUCCESS. If it is not
		an integer, it returns TIXML_WRONG_TYPE.

		A specialized but useful call. Note that for success it returns 0,
		which is the opposite of almost all other TinyXml calls.

</member>
<member name="M:TiXmlAttribute.QueryDoubleValue(System.Double*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="743">
QueryDoubleValue examines the value string. See QueryIntValue().
</member>
<member name="M:TiXmlAttribute.Next" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="759">
Get the next sibling attribute in the DOM. Returns null at end.
</member>
<member name="M:TiXmlAttribute.Previous" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="762">
Get the previous sibling attribute in the DOM. Returns null at beginning.
</member>
<member name="T:TiXmlElement" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="834">
The element is a container class. It has a value, the element name,
	and can contain other elements, text, comments, and unknowns.
	Elements also contain an arbitrary number of attributes.

</member>
<member name="M:TiXmlElement.#ctor(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="841">
Construct an element.
</member>
<member name="M:TiXmlElement.Attribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="855">
Given an attribute name, Attribute() returns the value
		for the attribute of that name, or null if none exists.

</member>
<member name="M:TiXmlElement.Attribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Int32*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="860">
Given an attribute name, Attribute() returns the value
		for the attribute of that name, or null if none exists.
		If the attribute exists and can be converted to an integer,
		the integer value will be put in the return 'i', if 'i'
		is non-null.

</member>
<member name="M:TiXmlElement.Attribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Double*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="868">
Given an attribute name, Attribute() returns the value
		for the attribute of that name, or null if none exists.
		If the attribute exists and can be converted to an double,
		the double value will be put in the return 'd', if 'd'
		is non-null.

</member>
<member name="M:TiXmlElement.QueryIntAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Int32*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="876">
QueryIntAttribute examines the attribute - it is an alternative to the
		Attribute() method with richer error checking.
		If the attribute is an integer, it is stored in 'value' and 
		the call returns TIXML_SUCCESS. If it is not
		an integer, it returns TIXML_WRONG_TYPE. If the attribute
		does not exist, then TIXML_NO_ATTRIBUTE is returned.

</member>
<member name="M:TiXmlElement.QueryDoubleAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Double*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="884">
QueryDoubleAttribute examines the attribute - see QueryIntAttribute().
</member>
<member name="M:TiXmlElement.QueryFloatAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Single*)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="886">
QueryFloatAttribute examines the attribute - see QueryIntAttribute().
</member>
<member name="M:TiXmlElement.SetAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="896">
Sets an attribute of name to a given value. The attribute
		will be created if it does not exist, or changed if it does.

</member>
<member name="M:TiXmlElement.SetAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="914">
Sets an attribute of name to a given value. The attribute
		will be created if it does not exist, or changed if it does.

</member>
<member name="M:TiXmlElement.SetDoubleAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Double)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="919">
Sets an attribute of name to a given value. The attribute
		will be created if it does not exist, or changed if it does.

</member>
<member name="M:TiXmlElement.RemoveAttribute(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="924">
Deletes an attribute with the given name.

</member>
<member name="M:TiXmlElement.GetText" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="936">
Convenience function for easy access to the text inside an element. Although easy
		and concise, GetText() is limited compared to getting the TiXmlText child
		and accessing it directly.
	
		If the first child of 'this' is a TiXmlText, the GetText()
		returns the character string of the Text node, else null is returned.

		This is a convenient method for getting the text of simple contained text:
		@verbatim
		<foo>This is text</foo>
		const char* str = fooElement-&gt;GetText();
		@endverbatim

		'str' will be a pointer to "This is text". 
		
		Note that this function can be misleading. If the element foo was created from
		this XML:
		@verbatim
		<foo><b>This is text</b></foo> 
		@endverbatim

		then the value of str would be null. The first child node isn't a text node, it is
		another element. From this XML:
		@verbatim
		<foo>This is <b>text</b></foo> 
		@endverbatim
		GetText() will return "This is ".

		WARNING: GetText() accesses a child node - don't become confused with the 
				 similarly named TiXmlHandle::Text() and TiXmlNode::ToText() which are 
				 safe type casts on the referenced node.

</member>
<member name="M:TiXmlElement.Clone" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="970">
Creates a new Element and returns it - the returned element is a copy.
</member>
<member name="T:TiXmlComment" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1006">
An XML comment.

</member>
<member name="M:TiXmlComment.#ctor" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1011">
Constructs an empty comment.
</member>
<member name="M:TiXmlComment.Clone" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1018">
Returns a copy of this Comment.
</member>
<member name="M:TiXmlComment.Print(_iobuf*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1020">
Write this Comment to a FILE stream.
</member>
<member name="T:TiXmlText" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1045">
XML text. A text node can have 2 ways to output the next. "normal" output 
	and CDATA. It will default to the mode it was parsed from the XML file and
	you generally want to leave it alone, but you can change the output mode with 
	SetCDATA() and query it with CDATA().

</member>
<member name="M:TiXmlText.#ctor(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1054">
Constructor for text element. By default, it is treated as 
		normal, encoded text. If you want it be output as a CDATA text
		element, set the parameter _cdata to 'true'

</member>
<member name="M:TiXmlText.Print(_iobuf*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1077">
Write this text object to a FILE stream.
</member>
<member name="M:TiXmlText.CDATA" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1080">
Queries whether this represents text using a CDATA section.
</member>
<member name="M:TiXmlText.SetCDATA(System.Boolean)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1082">
Turns on or off a CDATA representation of text.
</member>
<member name="M:TiXmlText.Clone" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1091">
 [internal use] Creates a new Element and returns it.
</member>
<!-- Отмена неверно сформированного комментария XML-документа для члена "T:TiXmlDeclaration". -->
<member name="M:TiXmlDeclaration.#ctor" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1123">
Construct an empty declaration.
</member>
<member name="M:TiXmlDeclaration.#ctor(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1133">
Construct.
</member>
<member name="M:TiXmlDeclaration.Version" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1143">
Version. Will return an empty string if none was found.
</member>
<member name="M:TiXmlDeclaration.Encoding" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1145">
Encoding. Will return an empty string if none was found.
</member>
<member name="M:TiXmlDeclaration.Standalone" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1147">
Is this a standalone document?
</member>
<member name="M:TiXmlDeclaration.Clone" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1150">
Creates a copy of this Declaration and returns it.
</member>
<member name="M:TiXmlDeclaration.Print(_iobuf*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1152">
Print this declaration to a FILE stream.
</member>
<member name="T:TiXmlUnknown" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1176">
Any tag that tinyXml doesn't recognize is saved as an
	unknown. It is a tag of text, but should not be modified.
	It will be written back to the XML, unchanged, when the file
	is saved.

	DTD tags get thrown into TiXmlUnknowns.

</member>
<member name="M:TiXmlUnknown.Clone" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1192">
Creates a copy of this Unknown and returns it.
</member>
<member name="M:TiXmlUnknown.Print(_iobuf*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1194">
Print this Unknown to a FILE stream.
</member>
<member name="T:TiXmlDocument" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1215">
Always the top level node. A document binds together all the
	XML pieces. It can be saved, loaded, and printed to the screen.
	The 'value' of a document node is the xml file name.

</member>
<member name="M:TiXmlDocument.#ctor" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1222">
Create an empty document, that has no name.
</member>
<member name="M:TiXmlDocument.#ctor(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1224">
Create a document with a name. The name of the document is also the filename of the xml.
</member>
<member name="M:TiXmlDocument.LoadFile(TiXmlEncoding)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1237">
Load a file using the current document value.
		Returns true if successful. Will delete any existing
		document data before loading.

</member>
<member name="M:TiXmlDocument.SaveFile" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1242">
Save a file using the current document value. Returns true if successful.
</member>
<member name="M:TiXmlDocument.LoadFile(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,TiXmlEncoding)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1244">
Load a file using the given filename. Returns true if successful.
</member>
<member name="M:TiXmlDocument.SaveFile(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1246">
Save a file using the given filename. Returns true if successful.
</member>
<member name="M:TiXmlDocument.LoadFile(_iobuf*,TiXmlEncoding)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1248">
Load a file using the given FILE*. Returns true if successful. Note that this method
		doesn't stream - the entire object pointed at by the FILE*
		will be interpreted as an XML file. TinyXML doesn't stream in XML from the current
		file location. Streaming may be added in the future.

</member>
<member name="M:TiXmlDocument.SaveFile(_iobuf*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1254">
Save a file using the given FILE*. Returns true if successful.
</member>
<member name="M:TiXmlDocument.Parse(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,TiXmlParsingData*,TiXmlEncoding)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1270">
Parse the given null terminated block of xml data. Passing in an encoding to this
		method (either TIXML_ENCODING_LEGACY or TIXML_ENCODING_UTF8 will force TinyXml
		to use that encoding, regardless of what TinyXml might otherwise try to detect.

</member>
<member name="M:TiXmlDocument.RootElement" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1276">
Get the root element -- the only top level element -- of the document.
		In well formed XML, there should only be one. TinyXml is tolerant of
		multiple elements at the document level.

</member>
<member name="M:TiXmlDocument.Error" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1283">
If an error occurs, Error will be set to true. Also,
		- The ErrorId() will contain the integer identifier of the error (not generally useful)
		- The ErrorDesc() method will return the name of the error. (very useful)
		- The ErrorRow() and ErrorCol() will return the location of the error (if known)

</member>
<member name="M:TiXmlDocument.ErrorDesc" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1290">
Contains a textual (english) description of the error if one occurs.
</member>
<member name="M:TiXmlDocument.ErrorId" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1293">
Generally, you probably want the error string ( ErrorDesc() ). But if you
		prefer the ErrorId, this function will fetch it.

</member>
<member name="M:TiXmlDocument.ErrorRow" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1298">
Returns the location (if known) of the error. The first column is column 1, 
		and the first row is row 1. A value of 0 means the row and column wasn't applicable
		(memory errors, for example, have no row/column) or the parser lost the error. (An
		error in the error reporting, in that case.)

		@sa SetTabSize, Row, Column

</member>
<member name="M:TiXmlDocument.SetTabSize(System.Int32)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1308">
SetTabSize() allows the error reporting functions (ErrorRow() and ErrorCol())
		to report the correct values for row and column. It does not change the output
		or input in any way.
		
		By calling this method, with a tab size
		greater than 0, the row and column of each node and attribute is stored
		when the file is loaded. Very useful for tracking the DOM back in to
		the source file.

		The tab size is required for calculating the location of nodes. If not
		set, the default of 4 is used. The tabsize is set per document. Setting
		the tabsize to 0 disables row/column tracking.

		Note that row and column tracking is not supported when using operator&gt;&gt;.

		The tab size needs to be enabled before the parse or load. Correct usage:
		@verbatim
		TiXmlDocument doc;
		doc.SetTabSize( 8 );
		doc.Load( "myfile.xml" );
		@endverbatim

		@sa Row, Column

</member>
<member name="M:TiXmlDocument.ClearError" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1336">
If you have handled the error, it can be reset with this call. The error
		state is automatically cleared if you Parse a new XML block.

</member>
<member name="M:TiXmlDocument.Print" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1346">
Dump the document to standard out. 
</member>
<member name="M:TiXmlDocument.Print(_iobuf*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1349">
Print this Document to a FILE stream.
</member>
<!-- Отмена неверно сформированного комментария XML-документа для члена "T:TiXmlHandle". -->
<member name="M:TiXmlHandle.#ctor(TiXmlNode*)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1460">
Create a handle from any node (at any depth of the tree.) This can be a null pointer.
</member>
<member name="M:TiXmlHandle.#ctor(TiXmlHandle!System.Runtime.CompilerServices.IsConst*!System.Runtime.CompilerServices.IsImplicitlyDereferenced)" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1462">
Copy constructor
</member>
<member name="M:TiXmlHandle.FirstChild" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1466">
Return a handle to the first child node.
</member>
<member name="M:TiXmlHandle.FirstChild(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1468">
Return a handle to the first child node with the given name.
</member>
<member name="M:TiXmlHandle.FirstChildElement" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1470">
Return a handle to the first child element.
</member>
<member name="M:TiXmlHandle.FirstChildElement(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1472">
Return a handle to the first child element with the given name.
</member>
<member name="M:TiXmlHandle.Child(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1475">
Return a handle to the "index" child with the given name. 
		The first child is 0, the second 1, etc.

</member>
<member name="M:TiXmlHandle.Child(System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1479">
Return a handle to the "index" child. 
		The first child is 0, the second 1, etc.

</member>
<member name="M:TiXmlHandle.ChildElement(System.SByte!System.Runtime.CompilerServices.IsSignUnspecifiedByte!System.Runtime.CompilerServices.IsConst*,System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1483">
Return a handle to the "index" child element with the given name. 
		The first child element is 0, the second 1, etc. Note that only TiXmlElements
		are indexed: other types are not counted.

</member>
<member name="M:TiXmlHandle.ChildElement(System.Int32)" decl="true" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1488">
Return a handle to the "index" child element. 
		The first child element is 0, the second 1, etc. Note that only TiXmlElements
		are indexed: other types are not counted.

</member>
<member name="M:TiXmlHandle.Node" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1502">
Return the handle as a TiXmlNode. This may return null.
</member>
<member name="M:TiXmlHandle.Element" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1504">
Return the handle as a TiXmlElement. This may return null.
</member>
<member name="M:TiXmlHandle.Text" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1506">
Return the handle as a TiXmlText. This may return null.
</member>
<member name="M:TiXmlHandle.Unknown" decl="false" source="c:\work\design\2017\mtu\work\utils\lib_tinyxml\source\tinyxml.h" line="1508">
Return the handle as a TiXmlUnknown. This may return null;
</member>
</members>
</doc>