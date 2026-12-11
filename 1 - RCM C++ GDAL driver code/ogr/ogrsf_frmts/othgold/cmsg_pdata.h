/*! \file cmsg_pdata.h
    \brief CMsg Parsed Data Class
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    This class serves to create contact message data containers to help export message data to the OpenEV 
    OTH tool Module

    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef CMSG_PDATA_H_
#define CMSG_PDATA_H_

/****************************************/
/*! \class CMsgPData
    \brief Parsed Data Container Class

    This class is used to create an organized parsed data container to be used to export
    Gold Contact (CTC) Target messages to OTH Python Tool Module
*/
/****************************************/

class CMsgPData {

public:

  CMsgPData( );    //!< Constructor
  ~CMsgPData( );   //!< Destructor

  char * p_CTC_Track;         //!< Track Data
  char * p_CTC_Class_Name;    //!< Class-Name Data
  char * p_CTC_Type;          //!< Type Data
  char * p_CTC_Category;      //!< Category Data
  char * p_CTC_Flag;          //!< Flag (Country Code)
  char * p_CTC_Force_Code;    //!< Force Code Data
  char * p_CTC_UID;           //!< Unique ID Data
  char * p_CTC_CallSign;      //!< International radio callsign
  char * p_POS_Date;          //!< Date Data
  double p_POS_Latitude;      //!< Latitude Value
  double p_POS_Longitude;     //!< Longitude Value
  char * p_POS_Sensor_Code;   //!< Sensor Code Data
  char * p_POS_Course;        //!< Course Data
  char * p_POS_Speed;         //!< Speed Data
  char * p_POS_Source;        //!< Source Data
  char * p_RMKS_Text;         //!< Remarks Data
  char * p_RIG_Length;


  CMsgPData * m_pNextPMsg;    //!< Next Message Pointer

  char * MakeData( char * data, int nl = 0 );
  char * MakeData2( char * buffer, char * data, int nl = 0 );
  char * MakeEmpty( );
};

#endif // CMSG_PDATA_H_
