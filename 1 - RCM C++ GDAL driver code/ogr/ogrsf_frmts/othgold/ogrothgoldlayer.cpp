/*############################################################################
## (C) Her majesty the Queen in right of Canada as represented by
## the Minister of National Defence.
##
#############################################################################*/

#include "cpl_conv.h"
#include "cpl_string.h"
#include <string.h>

#include "ogr_othgold.h"
#include "cmsg.h"


void OGROTHGoldLayer::addFieldDefn(const char *name, OGRFieldType type)
{
	OGRFieldDefn oFieldTemplate( name, type );
    poFeatureDefn->AddFieldDefn( &oFieldTemplate );
}

/************************************************************************/
/*                            OGROTHGoldLayer()                         */
/* @param pszName: the name of the layer
 * @param raw_data: the OTH Gold text.  A copy will be made.
 */
/************************************************************************/
OGROTHGoldLayer::OGROTHGoldLayer(const char * pszName, const char *raw_data)
{

    nNextFID = 0;

    //create feature defintion
    //point layer, set contact metadata
    poFeatureDefn = new OGRFeatureDefn( pszName );
    poFeatureDefn->Reference();
    poFeatureDefn->SetGeomType( wkbPoint );

    addFieldDefn("CTC_Track", 		OFTString );
    addFieldDefn("CTC_Class_Name",	OFTString );
    addFieldDefn("CTC_Type", 		OFTString );
    addFieldDefn("CTC_Category", 	OFTString );
    addFieldDefn("CTC_Flag", 		OFTString );
    addFieldDefn("CTC_Force_Code", 	OFTInteger );
    addFieldDefn("CTC_UID", 		OFTString );
    addFieldDefn("CTC_CallSign",	OFTString );
    addFieldDefn("POS_Date", 		OFTString );
    addFieldDefn("POS_Sensor_Code",	OFTString );
    addFieldDefn("POS_Course_T", 	OFTReal );
    addFieldDefn("POS_Speed", 		OFTString );
    addFieldDefn("POS_Source", 		OFTString );
    addFieldDefn("RMKS_Text", 		OFTString );
    addFieldDefn("RIG_Length_FT", 	OFTInteger );

    // make new object
    p_cmsg = new CMsg();

    // parse raw data into OTH Parser structured data format
    p_cmsg->SetMessage(raw_data);
    p_cmsg->ParseMsg();
    p_cmsg->Extract();
}

/************************************************************************/
/*                            ~OGROTHGoldLayer()                            */
/************************************************************************/

OGROTHGoldLayer::~OGROTHGoldLayer()
{
	poFeatureDefn->Release();

	if (p_cmsg)
		delete p_cmsg;
}

/************************************************************************/
/*                            ResetReading()                            */
/************************************************************************/
void OGROTHGoldLayer::ResetReading()
{
	nNextFID = 0;
}

/************************************************************************/
/*                           GetNextFeature()                           */
/************************************************************************/
OGRFeature *OGROTHGoldLayer::GetNextFeature()
{
	return GetFeature(nNextFID++);
}

/************************************************************************/
/*                           GetFeature()                           */
/************************************************************************/
OGRFeature *OGROTHGoldLayer::GetFeature( long nFeatureId )
{
	if (p_cmsg==NULL)
		return NULL;
	if (nFeatureId < 0 || nFeatureId >= p_cmsg->GetNumPMsg())
		return NULL;

	// get contact data structure
	CMsgPData *p_data = p_cmsg->GetPMsg( nFeatureId+1 );

	OGRFeature *poFeature = new OGRFeature( poFeatureDefn );
	poFeature->SetGeometryDirectly( new OGRPoint( p_data->p_POS_Longitude, p_data->p_POS_Latitude ) );
	poFeature->SetFID( nFeatureId );


	if (p_data->p_CTC_Track) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_Track"), p_data->p_CTC_Track );
	if (p_data->p_CTC_Class_Name) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_Class_Name"), p_data->p_CTC_Class_Name );
	if (p_data->p_CTC_Type) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_Type"), p_data->p_CTC_Type );
	if (p_data->p_CTC_Category) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_Category"), p_data->p_CTC_Category );
	if (p_data->p_CTC_Flag) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_Flag"), p_data->p_CTC_Flag );
	if (p_data->p_CTC_Force_Code) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_Force_Code"), atoi(p_data->p_CTC_Force_Code) );
	if (p_data->p_CTC_UID) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_UID"), p_data->p_CTC_UID );
	if (p_data->p_CTC_CallSign) poFeature->SetField( poFeatureDefn->GetFieldIndex("CTC_CallSign"), p_data->p_CTC_CallSign );
	if (p_data->p_POS_Date) poFeature->SetField( poFeatureDefn->GetFieldIndex("POS_Date"), p_data->p_POS_Date );
	if (p_data->p_POS_Sensor_Code) poFeature->SetField( poFeatureDefn->GetFieldIndex("POS_Sensor_Code"), p_data->p_POS_Sensor_Code );
	if (p_data->p_POS_Course) poFeature->SetField( poFeatureDefn->GetFieldIndex("POS_Course_T"), atof(p_data->p_POS_Course) );
	if (p_data->p_POS_Speed) poFeature->SetField( poFeatureDefn->GetFieldIndex("POS_Speed"), p_data->p_POS_Speed );
	if (p_data->p_POS_Source) poFeature->SetField( poFeatureDefn->GetFieldIndex("POS_Source"), p_data->p_POS_Source );
	if (p_data->p_RMKS_Text) poFeature->SetField( poFeatureDefn->GetFieldIndex("RMKS_Text"), p_data->p_RMKS_Text );
	if (p_data->p_RIG_Length) poFeature->SetField( poFeatureDefn->GetFieldIndex("RIG_Length_FT"), atoi(p_data->p_RIG_Length) );

	return poFeature;
}

/************************************************************************/
/*                          GetFeatureCount()                           */
/************************************************************************/
GIntBig OGROTHGoldLayer::GetFeatureCount( int bForce )
{
	return static_cast<GIntBig>(p_cmsg->GetNumPMsg());
}
