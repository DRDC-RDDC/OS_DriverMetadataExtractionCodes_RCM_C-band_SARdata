/*! \file cmsg.h
    \brief  OTH Message Format Parser Class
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

    Usage is simple, create a new CMsg object passing the message buffer as a parameter dans call the ParseMsg 
    function to parse the entire message. Next call the data retreiving functions to get the needed data from the
    message.

    \note You can specify which message SET IDs the parser will recognize in a given message by adjusting the message
    SET recognition function CMsg::GetMsgType(). Unrecognized message SETs will be discarded by parser and leave only
    the desired SETs in the message parser.

    � Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef CMSG_H_
#define CMSG_H_

#include "cmsg_line_list.h"
#include "cmsg_pdata_list.h"

/****************************************/
/*! \class CMsg
    \brief OTH Gold Message Parsing Class

    Class that creates a linked list of message lines with a dynamic set of data pointers
    to retrieve individual data fields from message SET lines.
*/
/****************************************/

class CMsg {
  
public:
  
  CMsg( );      //!< Constructor
  ~CMsg( );     //!< Destructor
  
  void ParseMsg( );
  void SetMessage( const char * p_msg );
  void Extract( );  

  int GetMsgSetNum( char * type );
  int GetNumPMsg();
  CMsgPData * GetPMsg(int nItem);

  int GetMsgData( char * type , int nItem , int nDataField , char * buffer , int nBufSize);

  CMsg * m_pNextMsg;  //!< Pointer to next message (only used in a CMsg Linked List Wrapper)
  
protected:
  
  char * m_pMsg;  //!< Pointer to message buffer to be parsed
  char * m_pMsg_Start;  //!< Pointer to message buffer starting point (to delete message buffer)
  int  m_end;     //!< Message end value used in parsing 0 = no, 1 = end of line, 2 = end of message
  
  CMsgLineList * p_LineList;    //!< Message lines linked list object
  CMsgPDataList * p_PDataList;  //!< Parsed Message linked list object
  
  char * GetMsgValue( );
  
  CMSG_TYPE GetMsgType( char * p_type );

  int GetNumFields( );
  
  void SkipMsgLine( );
  
  void ParseLine( CMsgLine * p_Line );

  char* Filter( const char* p_msg );

};

#endif // CMSG_H_
