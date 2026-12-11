/*############################################################################
## (C) Her majesty the Queen in right of Canada as represented by
## the Minister of National Defence.
##
#############################################################################*/

#include "cpl_conv.h"
#include "cpl_string.h"

#include "ogr_othgold.h"
#include "miscfct.h"

#include <iostream>
using namespace std;

/************************************************************************/
/*                          OGROTHGoldDataSource()                          */
/************************************************************************/
OGROTHGoldDataSource::OGROTHGoldDataSource()
{
    pszName = NULL;
    papoLayers = NULL;
    nLayers = 0;
}

/************************************************************************/
/*                         ~OGROTHGoldDataSource()                         */
/************************************************************************/
OGROTHGoldDataSource::~OGROTHGoldDataSource()
{
    for( int i = 0; i < nLayers; i++ )
        delete papoLayers[i];
    CPLFree( papoLayers );

    CPLFree( pszName );
}

/************************************************************************/
/*                             Initialize()                             */
/************************************************************************/

int OGROTHGoldDataSource::Open( const char *pszFilename, int bUpdate )
{
    VSIStatBufL  stat;
    char* raw_data = NULL;

    pszName = CPLStrdup(pszFilename);

    //stat path.  Need an exisiting file or directory
    if( VSIStatExL( pszFilename, &stat, VSI_STAT_EXISTS_FLAG | VSI_STAT_NATURE_FLAG ) != 0
            || (!VSI_ISDIR(stat.st_mode) && !VSI_ISREG(stat.st_mode)) )
    {
            return NULL;
    }

    bool isRegularFile = (bool)VSI_ISREG(stat.st_mode);
    /* -------------------------------------------------------------------- */
    /*      Build a list of filenames we figure are OTHGold files.            */
    /* -------------------------------------------------------------------- */
    if( isRegularFile )	//a regular file
    {
            // --------------------------------------------------------------------
            //		check if the file header contains anything recognizable as an OTH-Gold message
            // --------------------------------------------------------------------
            if(!validateFile(pszFilename))
            {
                    return NULL;
            }

            //read the file
            raw_data = readFile(pszFilename);
    }
    else
    {
            //here pszFilename is actually the directory name
            std::string finalData= "";
            char      **papszCandidates = CPLReadDir( pszFilename );
            int       iCan, nCandidateCount = CSLCount( papszCandidates );
            bool foundValidFile = false;

            for( iCan = 0; iCan < nCandidateCount; iCan++ )
            {
                    char        *pszFileInDir;
                    const char  *pszCandidate = papszCandidates[iCan];

                    pszFileInDir =
                            CPLStrdup(CPLFormFilename(pszFilename, pszCandidate, NULL));

                    //stat path.  Need an exisiting file.
                    if( VSIStatExL( pszFileInDir, &stat, VSI_STAT_EXISTS_FLAG | VSI_STAT_NATURE_FLAG ) != 0 ||
                            !VSI_ISREG(stat.st_mode) )
                    {
                            CPLFree( pszFileInDir );
                            continue;
                    }

                    if(!validateFile( pszFileInDir))
                    {
                            CPLFree( pszFileInDir );
                            return NULL;
                    }

                    //read and parse the file
                    raw_data = readFile(pszFileInDir);
                    if (raw_data == NULL)
                    {
                            CPLFree( pszFileInDir );
                            return NULL;
                    }

                    finalData+=raw_data;

                    foundValidFile = true;

                    delete raw_data;
                    CPLFree( pszFileInDir );
            }

            if (!foundValidFile)
                    return NULL;

            raw_data = strdup(finalData.c_str());
    }

    /* -------------------------------------------------------------------- */
    /*      Create the layer object.                                        */
    /* -------------------------------------------------------------------- */
    OGROTHGoldLayer       *poLayer;

    //OGROTHGoldLayer makes a copy of the raw_data
    poLayer = new OGROTHGoldLayer(CPLGetBasename( pszFilename ), raw_data);

    poLayer->InitializeIndexSupport( pszFilename);

    /* -------------------------------------------------------------------- */
    /*      Add layer to data source layer list.                            */
    /* -------------------------------------------------------------------- */
    papoLayers = (OGROTHGoldLayer **)
           CPLRealloc( papoLayers,  sizeof(OGROTHGoldLayer *) * (nLayers+1) );
    papoLayers[nLayers++] = poLayer;

    delete raw_data;
    return TRUE;
}

/************************************************************************/
/*                           TestCapability()                           */
/************************************************************************/
int OGROTHGoldDataSource::TestCapability( const char * pszCap )
{
    return FALSE;
}

/************************************************************************/
/*                              GetLayer()                              */
/************************************************************************/
OGRLayer *OGROTHGoldDataSource::GetLayer( int iLayer )
{
    if( iLayer < 0 || iLayer >= nLayers )
        return NULL;
    else
        return papoLayers[iLayer];
}

bool OGROTHGoldDataSource::validateFile(const char* fileName)
{
	FILE *fp = VSIFOpen( fileName, "rb" );
	if( !fp )
		return NULL;

	char achHeader[23];
	if( VSIFRead( achHeader, sizeof(achHeader), 1, fp ) != 1 )
	{
		VSIFClose( fp );
		return NULL;
	}

	//check for JANAP-128 header and remove
	if( EQUALN(achHeader,"VZCZC", 5) ||
		EQUALN(achHeader,"ZNY UUUUU", 9) ||
		EQUALN(achHeader,"ZNR UUUUU", 9) ||
		EQUALN(achHeader,"U N C L A S S I F I E D", 23))
	{
		//search for the MSGID set
		//read more of the file - MSGID should be in the next 15 lines or so.
		//lines are generally very short - generously allot 32 characters per line.
		char achHeader2[15*32];
		if( VSIFRead( achHeader2, 1,sizeof(achHeader2), fp ) == 0 )
		{
			VSIFClose( fp );
			return NULL;
		}
		CPLString header(achHeader2);
		size_t foundMSGID = 0;
		do
		{
			foundMSGID = header.find("MSGID/", foundMSGID);
			if (foundMSGID==header.npos)
			{
				VSIFClose( fp );
				return NULL;
			}
		}
		//found MSGID, but it must be at the beginning of the line - if not search again
		while (header[foundMSGID-1] != '\n' && header[foundMSGID-1] != '\r');
	}
	else if(EQUALN(achHeader,"U N C L A S S I F I E D", 23))
	{
		VSIFClose( fp );
		return NULL;
	}
	else if (!EQUALN(achHeader,"MSGID/", 6))
	{
		VSIFClose( fp );
		return NULL;
	}
	VSIFClose( fp );

	return TRUE;
}

/* -------------------------------------------------------------------- */
/*      End: Roberto Dec 9th, 2018                                      */
/* -------------------------------------------------------------------- */