#include "TaskSerialize.h"


TaskSerialize::TaskSerialize(void):
	read("docs")
{
}


TaskSerialize::~TaskSerialize(void)
{
}


bool TaskSerialize::LoadTask(QString filename, FCS& fcs, QString& err)
{
	bool retVal = true;
	QFile* file = new QFile(filename); 
    if (!file->open(QIODevice::ReadOnly | QIODevice::Text)) {        
        err = "ошибка открытия файла!";
		return false;
    }
	
	if (!read.setContent(file)) {
		file->close();
		return false;
	}
	file->close();

	QDomElement docElem = read.documentElement();

	try {

		QDomNode node = docElem.firstChild();
		if(node.isNull())
			throw "Отсутствует корневой тег!";
		//node = node.nextSibling();
		//	throw "Второй вложенный элемент";
	
		QDomNodeList list = read.elementsByTagName("DESCRIPTION");
		if(list.isEmpty())
			throw "Нет описания в DESCRIPTION";
		fcs.descr =  list.at(0).nodeValue();
	
		list = read.elementsByTagName("TARGET");
		if(list.isEmpty())
			throw "Нет тэга TARGET";
		DeviceXmlToStruct(fcs.target, list.at(0));

		list = read.elementsByTagName("ETALON");
		if(list.isEmpty())
			throw "Нет тэга ETALON";
		DeviceXmlToStruct(fcs.etalon, list.at(0));

		list = read.elementsByTagName("ETALON2");
		if(list.isEmpty())
			throw "Нет тэга ETALON2";
		DeviceXmlToStruct(fcs.etalon2, list.at(0));

		list = read.elementsByTagName("FILES");
		if(list.isEmpty())
			throw "Нет тэга FILES";
		XmlToFiles(fcs.tests.files, list.at(0));

		list = read.elementsByTagName("TEST_SEL");
		if(list.isEmpty())
			throw "Нет тэга TEST_SEL";
		XmlToTestSelect(fcs.tests.sel, list.at(0));


		list = read.elementsByTagName("BASE");
		if(list.isEmpty())
			throw "Нет тэга BASE";
		XmlToTune(fcs.tests.base.tune, list.at(0));

		list = read.elementsByTagName("ROUND");
		if(list.isEmpty())
			throw "Нет тэга ROUND";
		RoundTestFromXml(fcs, list.at(0));

		list = read.elementsByTagName("TRANSMITE");
		if(list.isEmpty())
			throw "Нет тэга TRANSMITE";
		XmlToTuneTT(fcs.tests.transm.tune, list.at(0));

		list = read.elementsByTagName("SET_MESSAGES");
		if(list.isEmpty())
			throw "Нет тэга SET_MESSAGES";
		XmlToArrayMesss(&fcs.tests.base.arr, list.at(0));

		list = read.elementsByTagName("SET_TRM_MESS");
		if(list.isEmpty())
			throw "Нет тэга SET_TRM_MESS";
		XmlToArrayMesss(&fcs.tests.transm.arr, list.at(0));

		list = read.elementsByTagName("TRM_BUFF_DATAS");
		if(list.isEmpty())
			throw "Нет тэга TRM_BUFF_DATAS";
		XmlToDataBuffTrm(&fcs.tests.base.trmBuffDatas, list.at(0));

	}
	catch(char* s) {
		
		err = s;
		return false;
	}
	catch(QString &s) {
		err = s;
		return false;
	}
	catch(...) {
		err = "неизвестная ошибка (исключение)";
		return false;
	}
	return retVal;
}


bool TaskSerialize::SaveTask(QString filename, FCS& fcs, QString& err)
{
	bool retVal = true;

	QFile* file = new QFile(filename); 
    if (!file->open(QIODevice::WriteOnly | QIODevice::Text)) {        
        return false;
    }

try{
	write.setDevice(file);	
	
    write.setAutoFormatting(true);
    write.writeStartDocument();
	write.writeStartElement("MULTY");

	write.writeStartElement("DESCRIPTION");
	write.writeCharacters(fcs.descr);
	write.writeEndElement();

	DeviceStructToXml("TARGET", fcs.target);
	DeviceStructToXml("ETALON", fcs.etalon);
	DeviceStructToXml("ETALON2", fcs.etalon2);

	FilesToXml(fcs.tests.files);

	write.writeStartElement("TEST_SEL");
	QString s;
	switch(fcs.tests.sel) {
		case TS_ROUND: s = "ROUND"; break;
		case TS_TRANSMIT: s = "TRANSMIT"; break;
		default: s = "BASE";
	}
	write.writeAttribute("current", s);
	write.writeEndElement();

	TuneToXml("BASE", fcs.tests.base.tune);
	RoundTestToXml(fcs);
	TuneTrmToXml("TRANSMITE", fcs.tests.transm.tune);
	//RamTestToXml(fcs);
	ArrayMessToXml("SET_MESSAGES", Glo::my()->getArray());
	ArrayMessToXml("SET_TRM_MESS", Glo::my()->getArrayTT());
	DataBuffTrmToXml("TRM_BUFF_DATAS", &fcs.tests.base.trmBuffDatas);

	write.writeEndElement();
    write.writeEndDocument();	
	}
	catch(char* s) {
		err = s;
		retVal = false;
	}
	catch(...) {
		err = "неизвестная ошибка (исключение)";
		retVal = false;
	}

	file->close();

	return retVal;
}


void 
TaskSerialize::DeviceXmlToStruct(DevSI& dev, QDomNode node)
{
	QString bus, logic;
	QString s, v;
	QDomNamedNodeMap attrs = node.attributes();

	for(int i=0; i<attrs.size(); i++) {
		
		s = attrs.item(i).nodeName();
		v = attrs.item(i).nodeValue();
		if(s == "present")
			dev.present = StringToBool(attrs.item(i).nodeValue());
		else if(s == "bus")
			bus = attrs.item(i).nodeValue();
		else if(s == "logic")
			logic = attrs.item(i).nodeValue();
		else if(s == "role")
			dev.devParams.role = Utilitarian::RoleFromStr(v);
		else if(s == "slot")
			dev.devParams.slot = v.toInt();
		else if(s == "modes")
			dev.devParams.modes = Utilitarian::ModesFromStr(v);
		else if(s == "mem") 
			dev.devParams.mem = (v == "INT") ? MEM_INTERNAL : MEM_EXTERNAL;
		else if(s == "freq")
			dev.devParams.freq = Utilitarian::ClockFromStr(v);
		else if(s == "cash")
			dev.devParams.cashOn = StringToBool(v);
		else if(s == "usb_power")
			dev.devParams.usbPwrExtern = StringToBool(v);

	}

	//dev.devParams.typeDevice.change(Utilitarian::TypeDevsFromStr(logic, bus));
}


void TaskSerialize::XmlToFiles(FilesOfSerial& fls, QDomNode node)
{
	QDomNode nd = node.firstChild();
	if(nd.isNull())
		throw "FILES не содержит вложенных тегов";
	while(!nd.isNull() ){
	
		QDomElement el = nd.toElement();
		QDomAttr atrb;
		if(el.tagName() == "LOG") {
			atrb = el.attributeNode("enable");
			fls.logFile = (atrb.value() == "YES");
			atrb = el.attributeNode("file");
			fls.logFileName = atrb.value();
		}
		else if(el.tagName() == "OFDAT"){
			atrb = el.attributeNode("enable");
			fls.ofdat = (atrb.value() == "YES");
			atrb = el.attributeNode("file");
			fls.ofdatFile = atrb.value();		
		}
		else if(el.tagName() == "DUMP"){
			atrb = el.attributeNode("all");
			fls.dump = (atrb.value() == "YES");
			atrb = el.attributeNode("onError");
			fls.dumpOnlyError = (atrb.value() == "YES");		
		}
		else if(el.tagName() == "BC"){
			atrb = el.attributeNode("enable");
			fls.bc = (atrb.value() == "YES");
			atrb = el.attributeNode("file");
			fls.bcTrace = atrb.value();		
		}
		else if(el.tagName() == "RT"){
			atrb = el.attributeNode("enable");
			fls.rt = (atrb.value() == "YES");
			atrb = el.attributeNode("file");
			fls.rtTrace = atrb.value();		
		}
		else if(el.tagName() == "MM"){
			atrb = el.attributeNode("enable");
			fls.mm = (atrb.value() == "YES");
			atrb = el.attributeNode("file");
			fls.mmTrace = atrb.value();		
		}
		else if(el.tagName() == "WM"){
			atrb = el.attributeNode("enable");
			fls.wm = (atrb.value() == "YES");
			atrb = el.attributeNode("file");
			fls.wmTrace = atrb.value();		
		}

		nd = nd.nextSibling();
	}

}


void 
TaskSerialize::XmlToTestSelect(TEST_SELECT& sel, QDomNode node)
{
		QDomElement el = node.toElement();
		QDomAttr atrb;
		atrb = el.attributeNode("current");
		hlp.AddFirst("BASE", TS_BASE);
		hlp.Add("ROUND", TS_ROUND);
		hlp.Add("TRANSMIT", TS_TRANSMIT);
		AHE r = hlp.WhatIs(atrb.value().toStdString());
		sel = (r == AHE_TOKEN) ? (TEST_SELECT) hlp.GetValue() : TS_BASE;
}


void TaskSerialize::XmlToTune(tun_struct& tune,  QDomNode node)
{
	QString s, v;
	QDomNode nd = node.firstChild();
	QString tag = node.toElement().tagName();
	if(nd.isNull())
		throw (QString(tag) + " не содержит вложенных тегов");
	QDomNamedNodeMap attrs = node.attributes();

	for(int i=0; i<attrs.size(); i++) {
		
		s = attrs.item(i).nodeName();
		v = attrs.item(i).nodeValue();
		if(s == "address")
			tune.address = v.toInt(); //StringToBool(attrs.item(i).nodeValue());
		else if(s == "channel")
			tune.channel = Utilitarian::ChannelFromStr(v);
		else if(s == "mode")
			tune.mode = Utilitarian::ModesFromStr(v);
		else if(s == "off_filter")
			tune.off_filter = StringToBool(v);
		else if(s == "mode_extended")
			tune.exParams.mode_extended = StringToBool(v);
		else if(s == "mode_alter_status")
			tune.mode_alter_status = StringToBool(v);
		else if(s == "time_gap") 
			tune.time_gap = v.toInt();
		else if(s == "stopTestOnError") 
			tune.stopTestsOnError = StringToBool(v);
		else if(s == "cfg6")
			tune.exParams.cfg6_.word = v.toUInt(0, 16);
		else if(s == "oid")
			tune.exParams.cfg2_oid = StringToBool(v);
	}
	
	
	while(!nd.isNull() ){
	
		QDomElement el = nd.toElement();
		QDomAttr atrb;
		if(el.tagName() == "BC") {
			atrb = el.attributeNode("on");
			tune.bc.on = StringToBool(atrb.value());
			atrb = el.attributeNode("off");
			tune.bc.off = StringToBool(atrb.value());
		}
		else if (el.tagName() == "RT") {
			atrb = el.attributeNode("diapason");
			tune.rt.diapason = StringToBool(atrb.value());			
			atrb = el.attributeNode("sa1");
			tune.rt.sa1 = atrb.value().toInt();
			atrb = el.attributeNode("sa2");
			tune.rt.sa2 = atrb.value().toInt();
		}

		nd = nd.nextSibling();
	}

}


void TaskSerialize::XmlToTuneTT(tun_struct_trm& tune,  QDomNode node)
{
	QString s, v;

	QString tag = node.toElement().tagName();
	QDomNamedNodeMap attrs = node.attributes();

	for(int i=0; i<attrs.size(); i++) { 
		
		s = attrs.item(i).nodeName();
		v = attrs.item(i).nodeValue();
		if(s == "address")
			tune.address = v.toInt(); 
		else if(s == "channel")
			tune.channel = Utilitarian::ChannelFromStr(v);
		else if(s == "diapason") 
			tune.diapason = StringToBool(v);
		else if(s == "sa1")
			tune.sa1 = v.toInt();
		else if(s == "sa2")
			tune.sa2 = v.toInt();
	}
}


void TaskSerialize::RoundTestFromXml(FCS& fcs, QDomNode node)
{
	QString s, v;
	QDomNode nd = node.firstChild();
	if(nd.isNull())
		throw "ROUND не содержит вложенных тегов";
	QDomNamedNodeMap attrs = node.attributes();

	for(int i=0; i<attrs.size(); i++) {
		
		s = attrs.item(i).nodeName();
		v = attrs.item(i).nodeValue();
		if(s == "timeFrame")
			fcs.tests.round.tune.timeFrame = v.toInt(); 
		else if(s == "channel")
			fcs.tests.round.tune.channel = Utilitarian::ChannelFromStr(v);
		else if(s == "timeMess")
			fcs.tests.round.tune.timeMess = v.toInt();

	}

	while(!nd.isNull() ){
	
		QDomElement el = nd.toElement();
		QDomAttr atrb;
		if(el.tagName() == "stopOn") {
			atrb = el.attributeNode("messStopOnErr");
			fcs.tests.round.tune.stopOn.messStopOnErr = StringToBool(atrb.value());
			atrb = el.attributeNode("frameStopOnErr");
			fcs.tests.round.tune.stopOn.frameStopOnErr = StringToBool(atrb.value());
			atrb = el.attributeNode("messStopOnSs");
			fcs.tests.round.tune.stopOn.messStopOnSs = StringToBool(atrb.value());
			atrb = el.attributeNode("frameStopOnSs");
			fcs.tests.round.tune.stopOn.frameStopOnSs = StringToBool(atrb.value());

		}
		else if (el.tagName() == "SET_RND_MSG") {

			XmlToArrayMesss(&fcs.tests.round.arr, nd);
		}

		nd = nd.nextSibling();
	}
}


void TaskSerialize::XmlToMessage(ValidateMess& mess, QDomNode node)
{
	QString s, v;
	QDomNode nd = node.firstChild();
	if(nd.isNull())
		throw "MESS не содержит вложенных тегов";
	QDomNamedNodeMap attrs = node.attributes();

	for(int i=0; i<attrs.size(); i++) {
		
		s = attrs.item(i).nodeName();
		v = attrs.item(i).nodeValue();
		if(s == "num")
			mess.number = v.toInt(); 
		else if(s == "com1")
			mess.com1.command = v.toInt(0, 16);
		else if(s == "com2")
			mess.com2.command = v.toInt(0, 16);
		else if(s == "stat1")
			mess.stat1.status = v.toInt(0, 16);
		else if(s == "stat2")
			mess.stat2.status = v.toInt(0, 16);
		else if(s == "loopback")
			mess.loopback = v.toInt(0, 16);
		else if(s == "gapTime")
			mess.gapTime = v.toInt();
		else if(s == "option")
			mess.option = v.toInt();
		else if(s == "type")
			mess.type = Utilitarian::TypeMessFromString(v, 2);
		else if(s == "channel")
			mess.channel = Utilitarian::CurChannelFromStr(v);
	}

	QDomElement ndata = node.firstChildElement("DATA");
	if(!ndata.isNull()) {
		QString txt = ndata.text();
		hlp.SetDelimiter(", ");
		hlp.HashString(txt.toStdString());
		std::string ss = hlp.GetFirstFlag();
		for(size_t i=0; i<mess.data_count(); i++) {
			mess.data[i] = hlp.StoI(ss, RC_HEX);
			ss = hlp.GetNextFlag();
		}
	}
}



void 
TaskSerialize::XmlToArrayMesss(MessagesArray* arr, QDomNode node)
{
	QString s, v;
	QDomNode nd = node.firstChild();
	QString tag = node.toElement().tagName();
	if(nd.isNull())
		return;
		//throw (tag + " не содержит вложенных тегов");
	QDomNamedNodeMap attrs = node.attributes();

	arr->clear();
	ValidateMess vm;

	while(!nd.isNull()) {

		XmlToMessage(vm, nd);
		arr->add(&vm);
		nd = nd.nextSibling();

	}
}


void 
TaskSerialize::XmlToDataBuffTrm(TwoDimensional* dim, QDomNode node)
{
	QString s, v;
	QDomNode nd = node.firstChild();
	QString tag = node.toElement().tagName();
	if(nd.isNull())
		throw (tag + " не содержит вложенных тегов");
	
	short numTag = 0;
	while(!nd.isNull()) {

		if(nd.toElement().tagName() != "DATA")
			throw (QString("нет ожидаемого тэга DATA"));
		
			QString txt = nd.toElement().text();
			hlp.SetDelimiter(", ");
			hlp.HashString(txt.toStdString());
			std::string ss = hlp.GetFirstFlag();
			for(size_t i=0; i<MAX_DATA_COUNT; i++) {
				dim->data[numTag][i] = hlp.StoI(ss, RC_HEX);
				ss = hlp.GetNextFlag();
			}
		
		numTag ++;
		if(numTag > 31)
			break;
		nd = nd.nextSibling();
	}
}


bool TaskSerialize::DeviceStructToXml(const QString& name, DevSI& dev)
{
    write.writeStartElement(name);
	QString s;
	write.writeAttribute("present", dev.present ? "YES" : "NO");
	//write.writeAttribute("bus", Utilitarian::BusToStr(dev.devParams.typeDevice));
	//write.writeAttribute("logic", Utilitarian::LogicToStr(dev.devParams.typeDevice));
	write.writeAttribute("role", Utilitarian::RoleToStr(dev.devParams.role));
	write.writeAttribute("slot", QString("%1").arg(dev.devParams.slot));
	write.writeAttribute("modes", Utilitarian::ModesToStr(dev.devParams.modes));
	write.writeAttribute("mem", (dev.devParams.mem == MEM_INTERNAL) ? "INT" : "EXT");
	write.writeAttribute("freq", Utilitarian::ClockToStr(dev.devParams.freq));
	write.writeAttribute("cash", dev.devParams.cashOn ? "YES" : "NO");
	write.writeAttribute("usb_power", dev.devParams.usbPwrExtern ? "YES" : "NO");
    write.writeEndElement(); // bookmark
	return true;
}

void TaskSerialize::FilesToXml(FilesOfSerial& fls)
{
	write.writeStartElement("FILES");
	 
	write.writeStartElement("LOG");
	write.writeAttribute("enable", fls.logFile ? "YES" : "NO");
	write.writeAttribute("file", fls.logFileName);
	write.writeEndElement();

	write.writeStartElement("OFDAT");
	write.writeAttribute("enable", fls.ofdat ? "YES" : "NO");
	write.writeAttribute("file", fls.ofdatFile);
	write.writeEndElement();

	write.writeStartElement("DUMP");
	write.writeAttribute("all", fls.dump ? "YES" : "NO");
	write.writeAttribute("onError", fls.dumpOnlyError ? "YES" : "NO");
	write.writeEndElement();

	write.writeStartElement("BC");
	write.writeAttribute("enable", fls.bc ? "YES" : "NO");
	write.writeAttribute("file", fls.bcTrace);
	write.writeEndElement();
	write.writeStartElement("RT");
	write.writeAttribute("enable", fls.rt ? "YES" : "NO");
	write.writeAttribute("file", fls.rtTrace);
	write.writeEndElement();
	write.writeStartElement("MM");
	write.writeAttribute("enable", fls.mm ? "YES" : "NO");
	write.writeAttribute("file", fls.mmTrace);
	write.writeEndElement();
	write.writeStartElement("WM");
	write.writeAttribute("enable", fls.wm ? "YES" : "NO");
	write.writeAttribute("file", fls.wmTrace);
	write.writeEndElement();

	write.writeEndElement();
}

void TaskSerialize::TuneToXml(const QString& name, tun_struct& tune)
{
	write.writeStartElement(name);

	write.writeAttribute("address", QString("%1").arg(tune.address));
	write.writeAttribute("channel", Utilitarian::ChannelToStr(tune.channel));
	write.writeAttribute("mode", Utilitarian::ModesToStr(tune.mode));
	write.writeAttribute("off_filter", tune.off_filter ? "YES" : "NO");
	write.writeAttribute("mode_extended", tune.exParams.mode_extended ? "YES" : "NO");
	write.writeAttribute("mode_alter_status", tune.mode_alter_status ? "YES" : "NO");
	write.writeAttribute("time_gap", QString("%1").arg(tune.time_gap));
	write.writeAttribute("stopTestOnError", tune.stopTestsOnError ? "YES" : "NO");
	write.writeAttribute("cfg6", QString("%1").arg(tune.exParams.cfg6_.word, 0, 16));
	write.writeAttribute("oid", tune.exParams.cfg2_oid ? "YES" : "NO");

	write.writeStartElement("BC");
	write.writeAttribute("on", tune.bc.on ? "YES" : "NO");
	write.writeAttribute("off", tune.bc.off ? "YES" : "NO");
	write.writeEndElement();

	write.writeStartElement("RT");
	write.writeAttribute("diapason", tune.rt.diapason ? "YES" : "NO");
	write.writeAttribute("sa1", QString("%1").arg(tune.rt.sa1));
	write.writeAttribute("sa2", QString("%1").arg(tune.rt.sa2));
	write.writeEndElement();

	write.writeEndElement();
}


void TaskSerialize::TuneTrmToXml(const QString& name, tun_struct_trm& tune)
{
	write.writeStartElement(name);

	write.writeAttribute("address", QString("%1").arg(tune.address));
	write.writeAttribute("channel", Utilitarian::ChannelToStr(tune.channel));
	write.writeAttribute("diapason", tune.diapason ? "YES" : "NO");
	write.writeAttribute("sa1", QString("%1").arg(tune.sa1));
	write.writeAttribute("sa2", QString("%1").arg(tune.sa2));

	write.writeEndElement();
}


void TaskSerialize::RoundTestToXml(FCS& fcs)
{
	write.writeStartElement("ROUND");

	write.writeAttribute("channel", Utilitarian::ChannelToStr(fcs.tests.round.tune.channel));
	write.writeAttribute("timeFrame", QString("%1").arg(fcs.tests.round.tune.timeFrame));
	write.writeAttribute("timeMess", QString("%1").arg(fcs.tests.round.tune.timeMess));
	
	write.writeStartElement("stopOn");
	write.writeAttribute("messStopOnErr", fcs.tests.round.tune.stopOn.messStopOnErr ? "YES" : "NO");
	write.writeAttribute("frameStopOnErr", fcs.tests.round.tune.stopOn.frameStopOnErr ? "YES" : "NO");
	write.writeAttribute("messStopOnSs", fcs.tests.round.tune.stopOn.messStopOnSs ? "YES" : "NO");
	write.writeAttribute("frameStopOnSs", fcs.tests.round.tune.stopOn.frameStopOnSs ? "YES" : "NO");
	write.writeEndElement();

	ArrayMessToXml("SET_RND_MSG", &fcs.tests.round.arr);

	write.writeEndElement();
}

void  TaskSerialize::MessageToXml(ValidateMess& mess)
{
	write.writeStartElement("MESS");

	write.writeAttribute("number", QString("%1").arg(mess.number));
	write.writeAttribute("type", Utilitarian::TypeMessToStr(mess.type, 2));
	write.writeAttribute("channel", Utilitarian::CurChannelToStr(mess.channel));
	write.writeAttribute("loopback", QString("%1").arg(mess.loopback, 4, 16, QLatin1Char('0')));
	write.writeAttribute("gapTime", QString("%1").arg(mess.gapTime));
	write.writeAttribute("option", QString("%1").arg(mess.option));
	write.writeAttribute("com1", QString("%1").arg(mess.com1.command, 4, 16, QLatin1Char('0')));
	write.writeAttribute("com2", QString("%1").arg(mess.com2.command, 4, 16, QLatin1Char('0')));
	write.writeAttribute("stat1", QString("%1").arg(mess.stat1.status, 4, 16, QLatin1Char('0')));
	write.writeAttribute("stat2", QString("%1").arg(mess.stat2.status, 4, 16, QLatin1Char('0')));

	QString str;
	write.writeStartElement("DATA");
	for(size_t i=0; i<mess.data_count(); i++)
		str += QString("%1,").arg(mess.data[i], 4, 16, QLatin1Char('0'));
	write.writeCharacters(str);
	write.writeEndElement();

	write.writeEndElement();
}

void 
TaskSerialize::ArrayMessToXml(QString tag, MessagesArray* arr)
{
	write.writeStartElement(tag);

	for(size_t i=0; i<arr->size(); i++) {
		
		MessageToXml(*(*arr)[i]);
	}
	write.writeEndElement();
}


void 
TaskSerialize::DataBuffTrmToXml(QString tag, TwoDimensional* dim)
{
	write.writeStartElement(tag);

	
	for(size_t sa=0; sa<MAX_SA_COUNT; sa++) {
		write.writeStartElement("DATA");
		QString str;
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			str += QString("%1,").arg(dim->data[sa][i], 4, 16, QLatin1Char('0'));
		write.writeCharacters(str);
		write.writeEndElement();
	}

	write.writeEndElement();	
}


bool TaskSerialize::StringToBool(const QString& str)
{
	if(str == "YES" || str == "yes" || str == "Y" || str == "y")
		return true;
	return  false;
}
