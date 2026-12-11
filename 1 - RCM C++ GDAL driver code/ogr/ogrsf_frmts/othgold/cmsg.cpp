/*! \file cmsg.cpp
    \brief  OTH Message Format Parser Class Functions
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    This class provided a simple but effective OTH gold message format parser. It cuts the input message string
    into a linked list of line objects identified by a SET ID each containing a list of pointers to the data
    contained in each line. This way of working ensures no extra memory is used for nothing.

    It also contains functions to retrieve the number of message lines of a given type, the number of data fields 
    in a message line or a given parameter of a given message line into a buffer for other some treatement by 
    another part of an application.

    Usage is simple, create a new CMsg object passing the message buffer as a parameter and call the CMsg::ParseMsg() 
    function to parse the entire message. Next call the data retreiving functions to get the needed data from the
    message.

    \note You can specify which message SET IDs the parser will recognize in a given message by adjusting the message
    SET recognition function CMsg::GetMsgType(). Unrecognized message SETs will be discarded by parser and leave only
    the desired SETs in the message parser.

    � Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#include "cmsg.h"
#include "OTH.h"
#include <stdio.h>
#include <string.h>

/****************************************/
/*! \fn CMsg::CMsg( )
    \brief Constructor

    Allocates a new CMsg Line Linked List\n
    Pointer to next message set to NULL
*/
/****************************************/

CMsg::CMsg( ) {
  
  // Create a new chained list to add the data lines
  this->p_LineList = new CMsgLineList( );
  this->p_PDataList = new CMsgPDataList( );
  this->m_pNextMsg = NULL;
}

/****************************************/
/*! \fn CMsg::~CMsg( )
    \brief Destructor

    Deletes the CMsg Line Linked List
*/
/****************************************/

CMsg::~CMsg( ) {
  
  // destroy chained list
  delete this->p_LineList;
  delete this->p_PDataList;

  if (this->m_pMsg_Start) delete this->m_pMsg_Start;
}

// function to filter out the message
// original code filtered out the first message, now all messages are used
// additionally, this code filters out multiple newline characters and replaces \r with \n
//
char* CMsg::Filter( const char* p_msg ) {

  /*
  char * p_msgStart = NULL;
  char * p_msgEnd = NULL;

  // find starting point
  p_msgStart = strstr( this->m_pMsg, "MSGID" );

  // find ending point
  p_msgEnd = strstr( this->m_pMsg, "ENDAT" );

  // go at the end of ENDAT
  p_msgEnd = p_msgEnd + 5;
  p_msgEnd[0] = '\0';
  */
  //the above code selects only the first message in the string.
  //For this driver, we want all of the messages.
  const char * p_msgStart = p_msg;

  // calculate new string length
  int size = strlen(p_msgStart);
  char * temp = new char[size + 1];

  int i = 0;
  int k = 0;

  // filter loop - replace \r with \n and condense multiple \n characters into a single one.
  while ( i < size ) {
    
    if ( p_msgStart[i] == '\r' || p_msgStart[i] == '\n' ) {
      //move past multiple newline characters
      while ( p_msgStart[i] == '\r' || p_msgStart[i] == '\n') i++;
      temp[k++] = '\n'; //write a single newline
    }
    else
      temp[k++] = p_msgStart[i++];      //copy the non-newline character
  }

  // terminal char on temp
  temp[k] = 0;

  return temp;
}

// function to set the message for single file
void CMsg::SetMessage( const char * p_msg ) {
  //condense multiple newlines, replace /r with /n
  //and make a copy of p_msg
  this->m_pMsg = this->Filter(p_msg);
  this->m_pMsg_Start = this->m_pMsg;
}

/****************************************/
/*! \fn void CMsg::ParseMsg( )
    \brief Function that initiates the parsing of a tokened OTH Message

    Function parses the OTH Message retaining only the SETs recognized by the CMsg::GetMsgType() function. It
    parses each individual line assigning them a unique ID linked with the precedent function. Each line data is
    stored into a CMsgLineData array of \c char pointers pointing to the beginning of each data field.

    This way of precessing ensures no memory is wasted since no other copies of the message are being made during 
    the parsing process.

    The process of grabbing data from a message is in a query fashion processed by CMsg::GetNumParms(), CMsg::GetMsgSetNum()
    and CMsg::GetMsgData().
    
    \note Message lines not recognized are ignored by the parser and no data structure are built around them.
*/
/****************************************/

void CMsg::ParseMsg( ) {
  
  char * p_linetype;
  CMsgLine * p_Line;
  
  do {
    
    p_linetype = GetMsgValue( );
    
    //printf( "SET ID -> %s\n" , p_linetype );

    // line recognized
    if ( GetMsgType( p_linetype ) != ERROR ) {
      
      p_Line = new CMsgLine();
      p_Line->m_type = GetMsgType( p_linetype );
      
      this->p_LineList->AddLine( p_Line );
      
      this->ParseLine( p_Line );
    }
    // line not recognized, skipping
    else {
      
      this->SkipMsgLine( );
    }
  } while ( this->m_end != 2 );  
  //} while ( strcmp( "ENDAT" , p_linetype ) && this->m_end != 2 );
}

/****************************************/
/*! \fn void CMsg::ParseLine( CMsgLine * p_Line )
    \brief Function that parses an individual SET ID Data Line
    \param p_Line Line pointer to a message line object to store the data

    Function parses a OTH Message line and allocates a new CMsgLineData array to store
    the message line data
*/
/****************************************/

void CMsg::ParseLine( CMsgLine * p_Line ) {
  
  int nItem = this->GetNumFields( );
  
  CMsgLineData * pTemp = new CMsgLineData( nItem );

  int i = 0;
  
  while ( !this->m_end && i < nItem ) {
    
    pTemp->m_ppData[i] = this->GetMsgValue( );
    i++;
  }

  p_Line->m_pData = pTemp;
}

/****************************************/
/*! \fn void CMsg::SkipMsgLine( )
    \brief Function that skips an unrecognized SET message line
*/
/****************************************/

void CMsg::SkipMsgLine( ) {
  
  // loop
  while ( 1 ) {
    
    // newline
    if ( this->m_pMsg[0] == '\n' ) {
      
      this->m_pMsg++;

      // next char is a slash meaning, a continuing of the field data on newline
      if ( this->m_pMsg[0] == '/' ) {
   
        continue;
      }
      // new message line, stop
      else {

        return;
      }
    }
    else if ( this->m_pMsg[0] == '\0' ) {
      
      break;
    }
    
    this->m_pMsg++;
  }
}

/****************************************/
/*! \fn char * CMsg::GetMsgValue( )
    \brief Retrieve next message data value

    Function that cuts the message string with '\\0' chars and returns pointers
    to the beginning of the data field to be stored in the CMsgLineData array

    \return pointer at the beginning of the value
*/
/****************************************/

char * CMsg::GetMsgValue( ) {
  
  char * temp = this->m_pMsg;
  
  while (1) {
    
    // found the next slash, remplace by a NULL string terminator
    if ( this->m_pMsg[0] == '/' ) {
      
      this->m_pMsg[0] = '\0';
      this->m_pMsg++;
      this->m_end = 0;
      break;
    }
    // found a new line, replace by a NULL terminator 
    // and check if data continues on next line, else return End of Data
    else if ( this->m_pMsg[0] == '\n' ) {

      this->m_pMsg[0] = '\0';
      this->m_pMsg++;

      // data continues on next line      
      if ( this->m_pMsg[0] == '/' ) { 
        
        this->m_pMsg++;
        // haven't reached the end of the string
        this->m_end = 0;
      }
      // no more data, end of line
      else { 
        
        this->m_end = 1;
      }
      
      break;
    }
    // End of message found, return End of Data
    else if ( this->m_pMsg[0] == '\0' ) {
      
      this->m_end = 2;
      break;
    }
    
    this->m_pMsg++;
  }
  
  // return pointer to start of data field
  return temp;
}

/****************************************/
/*! \fn CMSG_TYPE CMsg::GetMsgType( char * type )
    \brief Function that returns a message type ID based on character version of SET
    \param type char buffer containint SET Line type
    \return CMSG_TYPE ID
*/
/****************************************/

CMSG_TYPE CMsg::GetMsgType( char * type ) {

  if ( !strcmp( type,"MSGID" ) )     return MSGID;
  else if ( !strcmp(type,"DEL" ) )   return DEL;
  else if ( !strcmp(type,"DLOB" ) )  return DLOB;
  else if ( !strcmp(type,"DPOS" ) )  return DPOS;
  else if ( !strcmp(type,"MRG" ) )   return MRG;
  else if ( !strcmp(type,"CTC" ) )   return CTC;
  else if ( !strcmp(type,"POS" ) )   return POS;
  else if ( !strcmp(type,"XPOS" ) )  return XPOS;
  else if ( !strcmp(type,"RAD" ) )   return RAD;
  else if ( !strcmp(type,"RADB" ) )  return RADB;
  else if ( !strcmp(type,"EOB" ) )   return EOB;
  else if ( !strcmp(type,"RMKS" ) )  return RMKS;
  else if ( !strcmp(type,"SIGNA" ) ) return SIGNA;
  else if ( !strcmp(type,"SIGAM" ) ) return SIGAM;
  else if ( !strcmp(type,"MODEG" ) ) return MODEG;
  else if ( !strcmp(type,"PRSNL" ) ) return PRSNL;
  else if ( !strcmp(type,"EQPT" ) )  return EQPT;
  else if ( !strcmp(type,"POW" ) )   return POW;
  else if ( !strcmp(type,"REFUG" ) ) return REFUG;
  else if ( !strcmp(type,"ENGAG" ) ) return ENGAG;
  else if ( !strcmp(type,"LOB" ) )   return LOB;
  else if ( !strcmp(type,"GOB" ) )   return GOB;
  else if ( !strcmp(type,"UIC" ) )   return UIC;
  else if ( !strcmp(type,"PAIR" ) )  return PAIR;
  else if ( !strcmp(type,"PCRFT" ) ) return PCRFT;
  else if ( !strcmp(type,"RIG" ) )   return RIG;
  else if ( !strcmp(type,"ARR" ) )   return ARR;
  else if ( !strcmp(type,"DEP" ) )   return DEP;
  else if ( !strcmp(type,"DES" ) )   return DES;
  else if ( !strcmp(type,"RTD" ) )   return RTD;
  else if ( !strcmp(type,"ENDAT" ) ) return ENDAT;
  return ERROR;
}

/****************************************/
/*! \fn int CMsg::GetNumFields( )
    \brief Function that returns the number of message line data parameters

    This function returns the number of data parameters contained in a message line
    to be used to provide the Data Array constructor the number of data items to be 
    allocated

    \return number of data parameters in the message line
*/
/****************************************/

int CMsg::GetNumFields( ) {

  char * temp = this->m_pMsg;

  int nParam = 1;

  while ( 1 ) {

    if ( temp[0] == '\0' ) return 0;

    else if ( temp[0] == '/' ) nParam++;

    else if ( temp[0] == '\n' ) {

      temp++;
      if ( temp[0] == '/' ) nParam++;
      else break;
    }

    temp++;
  }

  return nParam;
}

/****************************************/
/*! \fn int CMsg::GetMsgSetNum( char * type )
    \brief Function that returns the total number of messages lines of a given type in a message
    \param type String that identifies the message SET ID type to retrieve count in message

    This function returns the total number of matched message SET ID lines contained in a parsed message

    \return total number of matched lines
*/
/****************************************/

int CMsg::GetMsgSetNum( char * type ) {
  
  int i = 0;

  CMsgLine * p_line = NULL;
  CMSG_TYPE m_type = this->GetMsgType( type );

  // for each line
  while ( ( p_line = this->p_LineList->GetNextLine( p_line ) ) != NULL ) {

    // check type
    if ( p_line->m_type == m_type ) i++;
  }
  return i;
}

/****************************************/
/*! \fn int CMsg::GetMsgData( char * type , int nItem , int nDataField , char * buffer , int nBufSize )
    \brief Function that retreives a given message parameter into a given buffer
    \param type String that identifies the message SET ID type to retrieve the data from
    \param nItem number ranging from 1 to N (total number of lines matching type) identifying which 
    message line to retrieve the data from
    \param nDataField number ranging from 0 to M (total number of data fields of the message line) identifying
    which data field to retrieve
    \param buffer buffer to copy data to
    \param nBufSize buffer size to copy data to

    This function retrieves a data field matching message and field indexing in a parsed message into a given buffer

    \return -1 in case of failure to retrieve data
*/
/****************************************/

int CMsg::GetMsgData( char * type , int nItem , int nDataField , char * buffer , int nBufSize ) {
  
  // line match counter
  int i = 0;

  CMsgLine * p_line = NULL;
    //this->p_List->GetStartLine( );
  CMSG_TYPE m_type = this->GetMsgType( type );

  while ( ( p_line = this->p_LineList->GetNextLine( p_line ) ) != NULL ) {

    // matching Set Line, inc counter
    if ( p_line->m_type == m_type ) i++;

    // found the Nth SET Line
    if (i == nItem) { 

      CMsgLineData * p_Data = (CMsgLineData *) p_line->m_pData;

      if (p_Data->m_nItem < nDataField) return -1;
      else {
        
        strncpy(buffer, p_Data->m_ppData[nDataField-1],nBufSize-1);
        //buffer[nBufSize-1] = '\0';
        return 1;
      }
    }
  }

  return -1;
}

/****************************************/
/*! \fn void CMsg::Extract()
    \brief Function to extract CTC Gold Message Data
    
    This function extracts CTC OTH Gold Message data into a CMsgPData container structure to
    be used to export the data to the Python OTH Module. It adds the new CMsgPData to a CMsgPDataList linked
    list object.
*/
/****************************************/

void CMsg::Extract() {

  // line pointer
  CMsgLine * p_line = NULL;
  // Parsed Data object pointer
  CMsgPData * p_data = NULL;

  int nfields;

  while ( ( p_line = this->p_LineList->GetNextLine( p_line ) ) != NULL ) {

    // reset every line
    nfields = p_line->m_pData->m_nItem;

    // CTC - Contact line
    if (p_line->m_type == CTC) {

      // define a new data object
      p_data = new CMsgPData( );

      this->p_PDataList->AddPMsg( p_data );

      if (p_data) {

        if (nfields > 0)
          p_data->p_CTC_Track = p_data->MakeData( p_line->m_pData->m_ppData[0] );

        else p_data->p_CTC_Track = p_data->MakeEmpty( );

        if (nfields > 1)
          p_data->p_CTC_Class_Name = p_data->MakeData( p_line->m_pData->m_ppData[1] );

        else p_data->p_CTC_Class_Name = p_data->MakeEmpty( );

        if (nfields > 3)
          p_data->p_CTC_Type = p_data->MakeData( p_line->m_pData->m_ppData[3] );

        else p_data->p_CTC_Type = p_data->MakeEmpty( );

        if (nfields > 4)
          p_data->p_CTC_Category = p_data->MakeData( p_line->m_pData->m_ppData[4] );
        
        else p_data->p_CTC_Category = p_data->MakeEmpty( );
        
        if (nfields > 6)
		  p_data->p_CTC_Flag = p_data->MakeData( p_line->m_pData->m_ppData[6] );

		else p_data->p_CTC_Flag = p_data->MakeEmpty( );

        if (nfields > 10)
          p_data->p_CTC_Force_Code = p_data->MakeData( p_line->m_pData->m_ppData[10] );
        else p_data->p_CTC_Force_Code = p_data->MakeEmpty( );
        
        if (nfields > 16)
          p_data->p_CTC_UID = p_data->MakeData( p_line->m_pData->m_ppData[16] );
        
        else p_data->p_CTC_UID = p_data->MakeEmpty( );

        if (nfields > 17)
		  p_data->p_CTC_CallSign = p_data->MakeData( p_line->m_pData->m_ppData[17] );

		else p_data->p_CTC_CallSign = p_data->MakeEmpty( );

      }
    }

    // POS - Position line
    else if (p_line->m_type == XPOS) {

      // if Data object defined
      if (p_data) {

        if (nfields < 3)
        	continue; //invalid XPOS set - must have at least the first 3 fields

        int ret;

        // Date Extraction
        p_data->p_POS_Date = new char[22];
        ret = OTH_XDate( p_line->m_pData->m_ppData[0], p_line->m_pData->m_ppData[1], p_data->p_POS_Date );
        if (ret==-1)
        	continue;	//invalid date

        // Position Extraction
        XPOS_CS coordSys;
        ret = OTH_XPosition( p_line->m_pData->m_ppData[2], &p_data->p_POS_Longitude, &p_data->p_POS_Latitude, &coordSys);
        if (ret==-1)
        	continue;	//invalid position

        if (nfields > 3)
          p_data->p_POS_Sensor_Code = p_data->MakeData( p_line->m_pData->m_ppData[3] );
        else p_data->p_POS_Sensor_Code = p_data->MakeEmpty( );

        if (nfields > 7)
          p_data->p_POS_Course = p_data->MakeData( p_line->m_pData->m_ppData[7] );
        else p_data->p_POS_Course = p_data->MakeEmpty( );

        if (nfields > 8)
          p_data->p_POS_Speed = p_data->MakeData( p_line->m_pData->m_ppData[8] );
        else p_data->p_POS_Speed = p_data->MakeEmpty( );

        if (nfields > 12)
          p_data->p_POS_Source = p_data->MakeData( p_line->m_pData->m_ppData[12] );
        else p_data->p_POS_Source = p_data->MakeEmpty( );
      }
    }

    // POS - Position line
    else if (p_line->m_type == POS) {

      // if Data object defined
      if (p_data) {

        // Date Extraction
        if (nfields > 0) { 

          p_data->p_POS_Date = new char[13];
          OTH_Date( p_line->m_pData->m_ppData[0], p_line->m_pData->m_ppData[1], p_data->p_POS_Date );
        }
        else p_data->p_POS_Date = p_data->MakeEmpty( );

        // Latitude Extraction
        if (nfields > 2)
          OTH_DMStoDEG( p_line->m_pData->m_ppData[2], &p_data->p_POS_Latitude );

        // Longitude Extraction
        if (nfields > 3)
          OTH_DMStoDEG( p_line->m_pData->m_ppData[3], &p_data->p_POS_Longitude );

        if (nfields > 4)
          p_data->p_POS_Sensor_Code = p_data->MakeData( p_line->m_pData->m_ppData[4] );
        
        else p_data->p_POS_Sensor_Code = p_data->MakeEmpty( );

        if (nfields > 8)
          p_data->p_POS_Course = p_data->MakeData( p_line->m_pData->m_ppData[8] );
        
        else p_data->p_POS_Course = p_data->MakeEmpty( );

        if (nfields > 9)
          p_data->p_POS_Speed = p_data->MakeData( p_line->m_pData->m_ppData[9] );
        
        else p_data->p_POS_Speed = p_data->MakeEmpty( );

        if (nfields > 13)
          p_data->p_POS_Source = p_data->MakeData( p_line->m_pData->m_ppData[13] );
        
        else p_data->p_POS_Source = p_data->MakeEmpty( );

      }
    }
    
    // RMKS - Remarks Data Line
    else if (p_line->m_type == RMKS) {

      // if Data object defined
      if (p_data) {

        // Remarks Extraction
        if (nfields > 0)
          p_data->p_RMKS_Text = p_data->MakeData2( p_data->p_RMKS_Text, p_line->m_pData->m_ppData[0], p_data->p_RMKS_Text!=NULL);

        else p_data->p_RMKS_Text = p_data->MakeEmpty( );
      }
    }

    // RIG - Rigging Data Line
    else if (p_line->m_type == RIG)
    {
      // if Data object defined
      if (p_data) {
            // Rig Extraction
            if (nfields > 5)
              p_data->p_RIG_Length = p_data->MakeData( p_line->m_pData->m_ppData[5]);
            else p_data->p_RIG_Length = p_data->MakeEmpty( );
      }
    }
  }
}

/****************************************/
/*! \fn int CMsg::GetNumPMsg()
    \brief Function returns the number of CMsgPData objects in the CMsgPDataList object (used for looping)
  
    \return number of objects
*/
/****************************************/

int CMsg::GetNumPMsg() {

  return this->p_PDataList->GetNumPMsg( );
}

/****************************************/
/*! \fn CMsgPData * CMsg::GetPMsg(int nItem)
    \brief Function returns the Nth CMsgPData object reference contained in the CMsgPDataList object
    \param nItem Nth CMsgPData object in list
  
    \return the Nth CMsgPData object or NULL if index is out of bounds
*/
/****************************************/

CMsgPData * CMsg::GetPMsg( int nItem ) {

  CMsgPData * p_data = NULL;

  int i = 1;
  while ( ( p_data = this->p_PDataList->GetNextPMsg( p_data ) ) != NULL ) {

    if (i == nItem) return p_data;

    i++;
  }

  return NULL;
}
