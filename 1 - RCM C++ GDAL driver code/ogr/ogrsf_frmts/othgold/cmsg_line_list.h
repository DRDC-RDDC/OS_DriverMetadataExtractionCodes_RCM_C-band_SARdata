/*! \file cmsg_line_list.h
    \brief  CMsg Data Lines (CMsgLine) Linked List Management Class
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    The CMsgLineList object lets the parser add dynamicaly new lines (CMsgLine) to the linked list of parsed message 
    lines. It also supports functions to access message lines to be used in search functions to retreive information
    in message lines.
    
    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef CMSG_LINE_LIST_H_
#define CMSG_LINE_LIST_H_

#include "cmsg_types.h"
#include "cmsg_line.h"

/****************************************/
/*! \class CMsgLineList
    \brief CMsg Data Lines (CMsgLine) Linked List Management Class

    This class manages the line structure of a parsed message. It links each line in the order they are parsed and
    has function to enable searching through the linked list for CMsgLine objects and the underlying CMsgLineData.
*/
/****************************************/

class CMsgLineList {

public:

  CMsgLineList( );    //!< Constructor
  ~CMsgLineList( );   //!< Destructor
  
  void AddLine( CMsgLine * p_line );
  CMsgLine * GetNextLine( CMsgLine * p_line );
  CMsgLine * GetStartLine( );
 
protected:
  
  int m_nLines;               //!< number of message lines in linked list
  CMsgLine * m_pStartLine;    //!< Starting line pointer
  CMsgLine * m_pCurrentLine;  //!< Current line pointer (last added)
};

#endif // CMSG_LINE_LIST_H_
