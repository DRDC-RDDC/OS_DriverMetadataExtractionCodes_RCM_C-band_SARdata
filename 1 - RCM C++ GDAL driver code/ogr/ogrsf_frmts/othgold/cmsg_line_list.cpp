/*! \file cmsg_line_list.cpp
    \brief  CMsg Data Lines (CMsgLine) Linked List Management Class Functions
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    The CMsgLineList object lets the parser add dynamicaly new lines (CMsgLine) to the linked list of parsed message lines. It
    also supports functions to access message lines to be used in search functions to retreive information in message
    lines.
    
    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#include <stdio.h>
#include "cmsg_line_list.h"

/****************************************/
/*! \fn CMsgLineList::CMsgLineList( )
    \brief Constructor

    Initializes the linked list mouvement pointers
*/
/****************************************/

CMsgLineList::CMsgLineList( ) {
  
  this->m_pStartLine = NULL;
  this->m_pCurrentLine = NULL;
  this->m_nLines = 0;
}

/****************************************/
/*! \fn CMsgLineList::~CMsgLineList( )
    \brief Destructor

    Deletes the allocated MSG_LINE structures contained in the linked list and each CMsgLineData
    arrays contained in the CMsgLine
*/
/****************************************/

CMsgLineList::~CMsgLineList( ) {
  
  CMsgLine * p_temp;
  
  // while we don't hit the end of chain
  while ( this->m_pStartLine != NULL ) {
    
    p_temp = this->m_pStartLine;
    this->m_pStartLine = this->m_pStartLine->m_pNextLine;
    
    // delete CMsgLineData Array object
    delete p_temp->m_pData;
    // delete MSG_LINE object
    delete p_temp;
  }
}

/****************************************/
/*! \fn void CMsgLineList::AddLine( CMsgLine * p_line )
    \brief Function to add a CMsgLine to the linked list
    \param p_line Pointer to a CMsgLine structure to be added to list
*/
/****************************************/

void CMsgLineList::AddLine( CMsgLine * p_line ) {
  
  if ( this->m_pStartLine == NULL ) {
    
    //printf("ADD Line 1\n");
    this->m_pStartLine = p_line;
    this->m_pCurrentLine = p_line;
    this->m_pCurrentLine->m_pNextLine = NULL;
  }
  else {
    
    //printf("ADD Line 2\n");
    this->m_pCurrentLine->m_pNextLine = p_line;
    p_line->m_pNextLine = NULL;
    this->m_pCurrentLine = p_line;
    //this->m_pCurrentLine->m_pNext = NULL;
  }
  this->m_nLines++;
}

/****************************************/
/*! \fn CMsgLine * CMsgLineList::GetStartLine( )
    \brief Function returns the starting point of linked list

    This function returns a pointer to the first CMsgLine element of the linked list. It 
    is mainly used in search routines.
*/
/****************************************/

CMsgLine * CMsgLineList::GetStartLine( ) {
  
  printf("Get Start Line\n");
  return this->m_pStartLine;
  
}

/****************************************/
/*! \fn CMsgLine * CMsgLineList::GetNextLine( CMsgLine * p_line )
    \brief Function returns the next CMsgLine relatively to the provided CMsgLine \b p_line
    \param p_line Pointer to a CMsgLine object

    This function returns a pointer to the next CMsgLine element from the element \b p_line. It 
    is mainly used in search routines to cycle through the list.
*/
/****************************************/

CMsgLine * CMsgLineList::GetNextLine( CMsgLine * p_line ) {
  
  //printf("Get Next Line\n");
  if (p_line == NULL) return this->m_pStartLine;
  return p_line->m_pNextLine;
}



