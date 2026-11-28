#pragma once

#include "includer.h"
#include <QXmlStreamReader>
#include <QDomDocument>
#include "N2Phelper.h"

class TaskSerialize
{
	QXmlStreamWriter write;
	QDomDocument read;
	
	PHelper hlp;

public:
	QString error;

	TaskSerialize(void);
	virtual ~TaskSerialize(void);

	bool LoadTask(QString filename, FCS& fcs, QString& err);
	bool SaveTask(QString filename, FCS& fcs, QString& err);

	bool DeviceStructToXml(const QString& name, DevSI& fcs);
	void FilesToXml(FilesOfSerial& fls);
	void TuneToXml(const QString& name, tun_struct& tune);
	void TuneTrmToXml(const QString& name, tun_struct_trm& tune);
	void RoundTestToXml(FCS& fcs);
	void MessageToXml(ValidateMess& mess);
	void ArrayMessToXml(QString tag, MessagesArray* arr);
	//void RamTestToXml(FCS& fcs);
	void DataBuffTrmToXml(QString tag, TwoDimensional* dim);

	void DeviceXmlToStruct(DevSI& dev, QDomNode node);
	void XmlToFiles(FilesOfSerial& fls, QDomNode node);
	void XmlToTune(tun_struct& tune, QDomNode node);
	void XmlToTuneTT(tun_struct_trm& tune, QDomNode node);
	void XmlToTestSelect(TEST_SELECT& sel, QDomNode node);
	void RoundTestFromXml(FCS& fcs, QDomNode node );
	void XmlToMessage(ValidateMess&, QDomNode node);
	void XmlToArrayMesss(MessagesArray* arr, QDomNode node);
	//void RamTestFromXml(FCS& fcs);
	void XmlToDataBuffTrm(TwoDimensional* dim, QDomNode node);

	bool StringToBool(const QString& str);

	//bool BoolVal(std::string str);
	//int IntVal(std::string str);
};

