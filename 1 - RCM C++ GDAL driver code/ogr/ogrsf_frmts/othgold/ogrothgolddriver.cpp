/*############################################################################
## (C) Her majesty the Queen in right of Canada as represented by
## the Minister of National Defence.
##
#############################################################################*/

#include "ogr_othgold.h"
#include "cpl_conv.h"


/************************************************************************/
/*                            ~OGROTHGoldDriver()                            */
/************************************************************************/
OGROTHGoldDriver::~OGROTHGoldDriver()
{
}

/************************************************************************/
/*                              GetName()                               */
/************************************************************************/
const char *OGROTHGoldDriver::GetName()
{
    return "OTHGold";
}

/************************************************************************/
/*                                Open()                                */
/************************************************************************/
OGRDataSource *OGROTHGoldDriver::Open( const char * pszFilename, int bUpdate )
{
	OGROTHGoldDataSource   *poDS = new OGROTHGoldDataSource();

	if( !poDS->Open( pszFilename, bUpdate ) )
    {
        delete poDS;
        return NULL;
    }
    else
        return poDS;
}

/************************************************************************/
/*                           TestCapability()                           */
/************************************************************************/
int OGROTHGoldDriver::TestCapability( const char * pszCap )
{
	if( EQUAL(pszCap,ODrCCreateDataSource) )
        return FALSE;
    else if( EQUAL(pszCap,ODrCDeleteDataSource) )
        return FALSE;
    else
        return FALSE;
}

/************************************************************************/
/*                           RegisterOGROTHGold()                           */
/************************************************************************/
void RegisterOGROTHGold()
{
    OGRSFDriverRegistrar::GetRegistrar()->RegisterDriver( new OGROTHGoldDriver );
}

