/*############################################################################
## (C) Her majesty the Queen in right of Canada as represented by
## the Minister of National Defence.
##
#############################################################################*/

#ifndef _OGR_OTHGOLD_H_INCLUDED
#define _OGR_OTHGOLD_H_INCLUDED

#include "ogrsf_frmts.h"
#include "cpl_error.h"

#include "cmsg.h"
#include <string.h>
/************************************************************************/
/*                            OGROTHGoldLayer                                */
/************************************************************************/
class OGROTHGoldLayer : public OGRLayer
{
    OGRFeatureDefn      *poFeatureDefn;

    CMsg				*p_cmsg;

    int                 nNextFID;

  public:
    OGROTHGoldLayer(const char * pszName, const char *raw_data);
    ~OGROTHGoldLayer();

    void        ResetReading();
    OGRFeature *GetNextFeature();
    OGRFeature *GetFeature( long nFeatureId );
	GIntBig GetFeatureCount( int bForce );
    
    OGRFeatureDefn *GetLayerDefn() { return poFeatureDefn; }

    int         TestCapability( const char * ) { return FALSE; }

  private:
    void addFieldDefn(const char *name, OGRFieldType type);
};

/************************************************************************/
/*                           OGROTHGoldDataSource                            */
/************************************************************************/
class OGROTHGoldDataSource : public OGRDataSource
{
    char               *pszName;

    OGROTHGoldLayer    **papoLayers;
    int                 nLayers;
    
  public:
                        OGROTHGoldDataSource();
                        ~OGROTHGoldDataSource();

    int                 Open( const char *pszFilename, int bUpdate );

    const char          *GetName() { return pszName; }

    int                 GetLayerCount() { return nLayers; }
    OGRLayer            *GetLayer( int );

    int                 TestCapability( const char * );

    bool 		validateFile(const char* fileName);
};

/************************************************************************/
/*                             OGROTHGoldDriver                             */
/************************************************************************/
class OGROTHGoldDriver : public OGRSFDriver
{
  public:
					~OGROTHGoldDriver();
                
    const char 		*GetName();
    OGRDataSource 	*Open( const char *, int );
    //OGRDataSource *CreateDataSource( const char *, char ** );
    //OGRErr        DeleteDataSource( const char *pszName );
    int         	TestCapability( const char * );
};


#endif /* ndef _OGR_OTHGOLD_H_INCLUDED */


