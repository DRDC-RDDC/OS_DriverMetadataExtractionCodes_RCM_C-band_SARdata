/*! \file OTH.h
    \brief  OTH Message Conversion Tools
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    These tools are used to convert certain data values contained in OTH Messages.

    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef OTH_H_
#define OTH_H_

enum XPOS_CS	//Coordinate system for XPOS position
{
	LL,
	UT,
	GR
};

int OTH_DMStoDEG( char * data, double * value );
int OTH_XPosition( char * data, double *x, double *y, XPOS_CS *coordSys);

bool OTH_CheckCRC( char * data );

int OTH_Date( char * data, char * month, char * buffer );
int OTH_XDate(char *dateTimeGroup, char *monthYear, char *buffer);

int ctoi(char c);

#endif // OTH_H_
