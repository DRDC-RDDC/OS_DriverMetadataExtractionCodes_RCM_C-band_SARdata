/*! \file OTH.cpp
    \brief  OTH Message Conversion Tools
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    These tools are used to convert certain data values contained in OTH Messages.

    Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "OTH.h"

int OTH_XDMStoLat( char *data, double *value);
int OTH_XDMStoLon( char *data, double *value);
int OTH_XDMStoDEG( char *data, double *value, bool isLat);

/****************************************/
/*! \fn int OTH_DMStoDEG( char * data, double * value )
    \brief Function converts Degre/Min OTH Long/Lat value to decimal degre value
    \param data data string to convert (must be in the form DDDMMZC (Long) or DDMMZC (Lat))
    \param value buffer to receive computed decimal value
    \return returns -1 if conversion fails

    This function converts a string containing a Long/Lat coordinate from an OTH Message and computes the equivalent
    decimale degre value of the data. Function also checks the CRC of the input string value. If conversion or CRC
    check fails, function returns -1
*/
/****************************************/

int OTH_DMStoDEG( char * data, double * value ) {

  // length of data determining if longitude or latitude
  int len = strlen( data );

  // letter N/S/W/E
  char letter = data[len - 2];

  // check CRC
  if ( !OTH_CheckCRC( data ) ) { 
    *value = 0;
    return -1;
  }

  double deg = 0;
  double min = 0;
  double sec = 0;

  // Extracting Deg Min values

  // longitude NNNNNAN
  if (len == 9) {
    
    deg = ctoi(data[0])*100 + ctoi(data[1])*10 + ctoi(data[2]);
    min = ctoi(data[3])*10 + ctoi(data[4]);
	sec = ctoi(data[5])*10 + ctoi(data[6]);
  }
  // latitude NNNNAN
  else {

    deg = ctoi(data[0])*10 + ctoi(data[1]);
    min = ctoi(data[2])*10 + ctoi(data[3]);
	sec = ctoi(data[4])*10 + ctoi(data[5]);
  }

  // compute value
  *value = deg + (min / 60) + (sec/3600);

  // signe change of South and West
  if (letter == 'W' || letter == 'S') *value = -(*value);

  // successful
  return 1;
}

/****************************************/
/*! \fn int OTH_XDMStoLat( char * data, double * value )
    \brief Function converts expanded Degre/Min OTH Lat value to decimal degree value
    \param data data string to convert
    \param value buffer to receive computed decimal value
    \return returns -1 if conversion fails

    This function converts a string containing a Lat coordinate from an OTH Message and computes the equivalent
    decimal degree value of the data. Function also checks the CRC of the input string value. If conversion or CRC
    check fails, function returns -1
*/
/****************************************/
int OTH_XDMStoLat( char *data, double *value)
{
	int len = strlen( data );
	if (len!=6 && len!=8 && len!=10 && len!=11)
	{
		*value = 0;
		return -1;
	}
	return OTH_XDMStoDEG(data, value,true);
}

/****************************************/
/*! \fn int OTH_XDMStoLon( char * data, double * value )
    \brief Function converts expanded Degre/Min OTH Lon value to decimal degree value
    \param data data string to convert
    \param value buffer to receive computed decimal value
    \return returns -1 if conversion fails

    This function converts a string containing a Lon coordinate from an OTH Message and computes the equivalent
    decimal degree value of the data. Function also checks the CRC of the input string value. If conversion or CRC
    check fails, function returns -1
*/
/****************************************/
int OTH_XDMStoLon( char *data, double *value)
{
	int len = strlen( data );
	if (len!=7 && len!=9 && len!=11 && len!=12)
	{
		*value = 0;
		return -1;
	}
	return OTH_XDMStoDEG(data, value,false);
}

//converts lat or lon strings to decimal value
//string length is assumed to be valid (6-12 characters)
int OTH_XDMStoDEG(char *data, double *value, bool isLat)
{
  // check CRC
  if (!OTH_CheckCRC(data))
  {
    *value = 0;
    return -1;
  }

  //extract the direction letter and replace with space
  //reason: atof usually stops at the first non-numeric character
  //except it recognizes the letter 'E' as representing exponents
  //so any easterly direction would be affected
  int letterIdx = strlen(data) - 2;	//it is always the second last character
  char letter = data[letterIdx];// letter N/S/W/E
  data[letterIdx] = ' ';

  int degree = 0;
  double minute = 0;
  double second = 0;

  //for lat, degree is 2 characters, for lon, degree is 3
  int i=0;	//data index
  if (isLat)
  {
	  degree = ctoi(data[0])*10 + ctoi(data[1]);
	  i=2;
	  if (degree<0 || degree>90)
		  return -1;
  }
  else
  {
	  degree = ctoi(data[0])*100 + ctoi(data[1])*10 + ctoi(data[2]);
	  i=3;
	  if (degree<0 || degree>180)
  		  return -1;
  }

  //the next 2 characters are the minute.  If the minute is followed by a decimal place,
  //it is a floating point value, otherwise the following values are the seconds
  if (data[i+2]=='.')
	  minute = atof(data+i);
  else
  {
	  //the next 2 characters are the (integer) minute ...
	  minute = ctoi(data[i])*10 + ctoi(data[i+1]);
	  //... and the following characters are the (floating-point) seconds
	  second = atof(data+i+2);
  }

  //error check the minutes and seconds
  if (minute<0.0||minute>60.0||second<0.0||second>60.0)
	  return -1;

  // compute value
  *value = degree + (minute/60.0) + (second/60.0/60.0);

  //sign change for South and West
  if (letter == 'W' || letter == 'S')
	  *value *= -1;

  // successful
  return 1;
}

/****************************************/
/*! \fn int OTH_XPosition( char * data, double * value )
    \brief Function converts expanded position (string) to x,y double values
    \param data data string to convert (must be in the form of the Position from XPOS set)
    \param x buffer to receive computed x value
    \param y buffer to receive computed y value
    \return returns -1 if conversion fails

    This function converts a string containing XPOS Position from an OTH Message and computes the equivalent
    decimal value of the data. Function also checks the CRC of the input string value. If conversion or CRC
    check fails, function returns -1
*/
/****************************************/
int OTH_XPosition( char *data, double *x, double *y, XPOS_CS *coordSys)
{
  // check CRC
  int dataLen = strlen(data);
  if ((dataLen<4 || dataLen>27))
	  return -1;

  //extract coordinate system
  if (!strncmp(data, "LL:", 3))
	  *coordSys = LL;
  else if (!strncmp(data, "UT:", 3))
  	  *coordSys = UT;
  else if (!strncmp(data, "GR:", 3))
  	  *coordSys = GR;
  else
  	  return -1;

  if (*coordSys==LL)
  {
	  //lat-long coordinate system: lat and long are separated by "-"
	  char* lat = data+3;	//lat starts immediately after the "LL:" directive
	  char* lon = strchr(lat, '-');
	  if (lon==NULL)// "-" not found - illegal format
		  return -1;
	  //replace the '-' with a string terminator and advance the lon pointer to the correct position
	  *lon++ = '\0';

	  //parse the lat and lon strings
	  if (OTH_XDMStoLat(lat, y)==-1 || OTH_XDMStoLon(lon, x)==-1)
		  return -1;
	  else
		  return 1;
  }
  else
	  //not implemented
	  return -1;
}

/****************************************/
/*! \fn bool OTH_CheckCRC( char * data )
    \brief Function checks the CRC value of a given OTH Message data value
    \param data data string to CRC check (must be a properly formated OTH Message 
    string Ex: DDHHMMZC, DDDMMZC, etc.)
    \return returns \b true or \b false
*/
/****************************************/

bool OTH_CheckCRC( char * data )
{
  //the checksum is defined as the last digit of the sum of all digits in the data
  //so for example: 482424.59N8   the sum of the digits is 38, decimal place and N are ignored,
  //so the '8' was appended as the checksum.

  int len = strlen( data );
  int CRC = (int) data[len - 1] - 48;	//the checksum from the file is the last character in the string
  int CRC2 = 0;	//the calculated checksum

  // CRC addition check
  for (int i=0; i<len-1; i++)
  {
    int digit = (int)data[i] - 48;	//convert the string character to integer
    if (digit<0 || digit>9)
      //only decimal digits are calculated as part of the checksum
      //there could be a decimal point or other characters which are ignore
      continue;
    CRC2 += digit;
  }
  // Get modulo 10 rest - just the last digit
  CRC2 %= 10;

  // CRC match, return true
  return CRC2 == CRC;
}

/****************************************/
/*! \fn int OTH_Date( char * data, char * month, char * buffer )
    \brief Function converts an OTH Message date string value to an UTC time value

    \param data date raw data
    \param month month string
    \param buffer to copy date too

    \return returns -1 if conversion fails
*/
/****************************************/

int OTH_Date( char * data, char * month, char * buffer ) {

  if ( !OTH_CheckCRC( data ) ) { 
    
    //printf("CRC Check Failed\n");

    buffer[0] = '\0';

    return -1;
  }
  else {
    
    buffer[0] = data[0];
    buffer[1] = data[1];
    buffer[2] = ' ';
    buffer[3] = month[0];
    buffer[4] = month[1];
    buffer[5] = month[2];
    buffer[6] = ' ';
    buffer[7] = data[2];
    buffer[8] = data[3];
    buffer[9] = ':';
    buffer[10] = data[4];
    buffer[11] = data[5];
    buffer[12] = '\0';
  }

  return 1;
}


/****************************************/
/*! \fn int OTH_XDate( char * dateTimeGroup, char * monthYear, char * buffer )
    \brief Function converts an expanded OTH Message date string value (from XPOS) to an UTC time value

    \param dateTimeGroup date time string - will be length and checksum verified (8-12 characters as per OTH-Gold spec)
    \param monthYear month-year string - will be length verified (5 characters as per OTH-Gold spec)
    \param buffer to copy date too (up to 21 characters)

    \return returns -1 if conversion fails
*/
/****************************************/
int OTH_XDate(char *dateTimeGroup, char *monthYear, char *buffer)
{
  int dateTimeLen = strlen(dateTimeGroup);
  int monthYearLen = strlen(monthYear);
  if ( (dateTimeLen<8 || dateTimeLen>12) ||
		  monthYearLen !=5 ||
		  !OTH_CheckCRC(dateTimeGroup))
  {
    buffer[0] = '\0';
    return -1;
  }
  else
  {
	int i=0;
	//day
    buffer[i++] = dateTimeGroup[0];
    buffer[i++] = dateTimeGroup[1];
    buffer[i++] = ' ';
    //month
    buffer[i++] = monthYear[0];
    buffer[i++] = monthYear[1];
    buffer[i++] = monthYear[2];
    buffer[i++] = ' ';
    //year
	buffer[i++] = monthYear[3];
	buffer[i++] = monthYear[4];
	buffer[i++] = ' ';
	//hour
    buffer[i++] = dateTimeGroup[2];
    buffer[i++] = dateTimeGroup[3];
    buffer[i++] = ':';
    //minute
    buffer[i++] = dateTimeGroup[4];
    buffer[i++] = dateTimeGroup[5];
    //second
    if (dateTimeLen>=10)
    {
    	buffer[i++] = ':';
		buffer[i++] = dateTimeGroup[6];
		buffer[i++] = dateTimeGroup[7];
    }
    //tenth of second
	if (dateTimeLen==12)
	{
		buffer[i++] = dateTimeGroup[8];	//the '.'
		buffer[i++] = dateTimeGroup[9];
	}

    buffer[i] = '\0';
  }
  return 1;
}

/****************************************/
/*! \fn int ctoi(char c)
    \brief Function converts a char number to it's numerical value
    \param c numerical caracter to be converted
    \return numerical value of the char number
*/
/****************************************/

int ctoi(char c) {
  return ( (int) c - 48 );
}
