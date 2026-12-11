/*! \file cmsg_pdata_list.h
    \brief  CMsg Parsed Data (CMsgPData) Linked List Management Class
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    This class is used to maintain a linked list of CMsgPData objects.

    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef CMSG_PDATA_LIST_H_
#define CMSG_PDATA_LIST_H_

//#include "cmsg_types.h"
#include "cmsg_pdata.h"

/****************************************/
/*! \class CMsgPDataList
    \brief CMsg Parsed Data (CMsgPData) Linked List Management Class

    This class is used to manage a linked list of CMsgPData objects to store parsed data extracted from an OTH
    Gold Message
*/
/****************************************/

class CMsgPDataList {

public:

  CMsgPDataList( );    //!< Constructor
  ~CMsgPDataList( );   //!< Destructor
  
  void AddPMsg( CMsgPData * p_data );
  CMsgPData * GetNextPMsg( CMsgPData * p_data );
  CMsgPData * GetStartPMsg( );

  int GetNumPMsg() { return this->m_nPMsg; };
 
protected:
  
  int m_nPMsg;                 //!< number of message lines in linked list
  CMsgPData * m_pStartPMsg;    //!< Starting line pointer
  CMsgPData * m_pCurrentPMsg;  //!< Current line pointer (last added)
};

#endif // CMSG_PDATA_LIST_H_
