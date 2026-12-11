/*! \file cmsg_pdata_list.cpp
    \brief  CMsg Parsed Data (CMsgPData) Linked List Management Class Functions
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com

    This class is used to maintain a linked list of CMsgPData objects.
        
    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#include <stdio.h>
#include "cmsg_pdata_list.h"

/****************************************/
/*! \fn CMsgLineList::CMsgLineList( )
    \brief Constructor

    Initializes the linked list mouvement pointers
*/
/****************************************/

CMsgPDataList::CMsgPDataList( ) {
  
  this->m_pStartPMsg = NULL;
  this->m_pCurrentPMsg = NULL;
  this->m_nPMsg = 0;
}

/****************************************/
/*! \fn CMsgLineList::~CMsgLineList( )
    \brief Destructor

    Deletes the allocated MSG_LINE structures contained in the linked list and each CMsgLineData
    arrays contained in the CMsgLine
*/
/****************************************/

CMsgPDataList::~CMsgPDataList( ) {
  
  CMsgPData * p_temp;
  
  // while we don't hit the end of chain
  while ( this->m_pStartPMsg != NULL ) {
    
    p_temp = this->m_pStartPMsg;
    this->m_pStartPMsg = this->m_pStartPMsg->m_pNextPMsg;
    
    // delete CMsgPData object
    delete p_temp;
  }
}

/****************************************/
/*! \fn void CMsgPDataList::AddPMsg( CMsgPData * p_data )
    \brief Function to add a CMsgPData to the linked list
    \param p_data Pointer to a CMsgPData structure to be added to list
*/
/****************************************/

void CMsgPDataList::AddPMsg( CMsgPData * p_data ) {
  
  if ( this->m_pStartPMsg == NULL ) {
    
    this->m_pStartPMsg = p_data;
    this->m_pCurrentPMsg = p_data;
    this->m_pCurrentPMsg->m_pNextPMsg = NULL;
  }
  else {
    
    this->m_pCurrentPMsg->m_pNextPMsg = p_data;
    p_data->m_pNextPMsg = NULL;
    this->m_pCurrentPMsg = p_data;
  }
  this->m_nPMsg++;
}

/****************************************/
/*! \fn CMsgPData * CMsgPDataList::GetStartPMsg( )
    \brief Function returns the starting point of linked list

    This function returns a pointer to the first CMsgPData element of the linked list. It 
    is mainly used in search routines.
*/
/****************************************/

CMsgPData * CMsgPDataList::GetStartPMsg( ) {
  
  return this->m_pStartPMsg;
}

/****************************************/
/*! \fn CMsgPData * CMsgPDataList::GetNextPMsg( CMsgPData * p_data )
    \brief Function returns the next CMsgPData relatively to the provided CMsgPData \b p_data
    \param p_data Pointer to a CMsgPData object

    This function returns a pointer to the next CMsgPData element from the element \b p_data. It 
    is mainly used in search routines to cycle through the list.
*/
/****************************************/

CMsgPData * CMsgPDataList::GetNextPMsg( CMsgPData * p_data ) {
  
  if (p_data == NULL) return this->m_pStartPMsg;
  return p_data->m_pNextPMsg;
}





