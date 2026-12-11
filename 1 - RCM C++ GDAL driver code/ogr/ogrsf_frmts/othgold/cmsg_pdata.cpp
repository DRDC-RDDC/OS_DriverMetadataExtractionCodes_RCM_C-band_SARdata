/*! \file cmsg_pdata.cpp
    \brief  CMsg Parsed Data Class Functions
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    This class serves to create contact message data containers to help export message data to the OpenEV 
    OTH tool Module

    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#include "cmsg_pdata.h"
#include <stdio.h>
#include <string.h>

/****************************************/
/*! \fn CMsgPData::CMsgPData( )
    \brief Constructor

    Initialises pointers to NULL
*/
/****************************************/

CMsgPData::CMsgPData( ) { 

  m_pNextPMsg = NULL;

  p_CTC_Track = NULL;
  p_CTC_Class_Name = NULL;
  p_CTC_Type = NULL;
  p_CTC_Category = NULL;
  p_CTC_Flag = NULL;
  p_CTC_Force_Code = NULL;
  p_CTC_UID = NULL;
  p_CTC_CallSign = NULL;
  p_POS_Date = NULL;
  p_POS_Latitude = 0.0;
  p_POS_Longitude = 0.0;
  p_POS_Sensor_Code = NULL;
  p_POS_Course = NULL;
  p_POS_Speed = NULL;
  p_POS_Source = NULL;
  p_RMKS_Text = NULL;
  p_RIG_Length = NULL;
}
    
/****************************************/
/*! \fn CMsgPData::~CMsgPData( )
    \brief Destructor

    Destroys allocated memory space for data fields
*/
/****************************************/
CMsgPData::~CMsgPData( ) { 

  if (p_CTC_Track) delete []p_CTC_Track;
  if (p_CTC_Class_Name) delete []p_CTC_Class_Name;
  if (p_CTC_Type) delete []p_CTC_Type;
  if (p_CTC_Category) delete []p_CTC_Category;
  if (p_CTC_Flag) delete []p_CTC_Flag;
  if (p_CTC_Force_Code) delete []p_CTC_Force_Code;
  if (p_CTC_UID) delete []p_CTC_UID;
  if (p_CTC_CallSign) delete []p_CTC_CallSign;
  if (p_POS_Date) delete []p_POS_Date;
  if (p_POS_Sensor_Code) delete []p_POS_Sensor_Code;
  if (p_POS_Course) delete []p_POS_Course;
  if (p_POS_Speed) delete []p_POS_Speed;
  if (p_POS_Source) delete []p_POS_Source;
  if (p_RMKS_Text) delete []p_RMKS_Text;
}

/****************************************/
/*! \fn char * CMsgPData::MakeData( char * data, int nl )
    \brief Function creates a data block and copies the data into the newly made block
    \param data data to be copied into allocated new_data 
    \param nl add a newline at the end of the data for multi-line data purposes
    \return returns the newly created data block
*/
/****************************************/

char * CMsgPData::MakeData( char * data, int nl ) {
  
  char * new_data = NULL;
  
  if (data != NULL) {
    
    if (nl) {
      
      int len = strlen( data ) + 1;
      new_data = new char[ len + 1 ];
      strcpy(new_data, data);
      new_data[ len - 1] = '\n';
      new_data[ len ] = 0;
      
    }
    else {
      
      int len = strlen( data );
      new_data = new char[ len + 1 ];
      strcpy(new_data, data);
      new_data[ len ] = 0;
    }
  }
  
  return new_data;
}

/****************************************/
/*! \fn char * CMsgPData::MakeData2( char * buffer, char * data, int nl )
    \brief Function creates a data block and copies the data into the newly made block after adding the buffer data first
    \param buffer data buffer to be copied before adding new data
    \param data data to be copied into allocated new_data 
    \param nl add a newline at the end of the buffer for multi-line data purposes
    \return returns the newly created data block
*/
/****************************************/

char * CMsgPData::MakeData2( char * buffer, char * data, int nl ) {
  
  char * new_data = NULL;

  if (buffer != NULL) {

    int len = strlen(buffer) + strlen(data) + 1;

    new_data = new char[len + 1];
    strcpy( new_data, buffer );
    strcat( new_data, "\n");
    strcat( new_data, data );

    delete buffer;
  }
  else {
    
    new_data = this->MakeData( data , nl);
    
  }

  return new_data;
}

/****************************************/
/*! \fn char * CMsgPData::MakeEmpty( )
    \brief Function creates a an empty string block for empty data parameters
    \return returns the newly created data block
*/
/****************************************/

char * CMsgPData::MakeEmpty( ) {

  char * empty = new char[1];
  empty[0] = '\0';
  return empty;
}
