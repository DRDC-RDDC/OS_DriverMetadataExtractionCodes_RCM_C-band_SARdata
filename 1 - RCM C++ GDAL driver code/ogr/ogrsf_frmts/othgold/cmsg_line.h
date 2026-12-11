/*! \file cmsg_line.h
    \brief  Message Line Class
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    The CMsgLine is the message line object used to store informations on a message line as it's SET type and a pointer
    to it's CMsgLineData data array. It also contains a pointer to another CMsgLine structure used by the CMsgLineList
    object to maintain a linked list of the parsed message lines.
    
    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef CMSG_LINE_H_
#define CMSG_LINE_H_

#include <stdio.h>

#include "cmsg_types.h"
#include "cmsg_line_data.h"

/****************************************/
/*! \class CMsgLine
    \brief Message Line Class

    Class used to identify a message line by a unique ID. Also contains a CMsgLineData pointer to it's data and a
    CMsgLine pointer used by the CMsgLineList object to manage a linked list of message lines.
*/
/****************************************/

class CMsgLine {

public :

  CMSG_TYPE m_type;         //!< Type of message
  CMsgLineData * m_pData;   //!< Pointer to line data array
  CMsgLine * m_pNextLine;   //!< Pointer to next message line

  /** Constructor */
  /*! \fn CMsgLine::CMsgLine()
      \brief Constructor
  */
  CMsgLine() { this->m_pData = NULL; this->m_pNextLine = NULL; };
  /** Destructor */
  /*! \fn CMsgLine::~CMsgLine()
      \brief Destructor
  */
  ~CMsgLine() { };
};


#endif // CMSG_LINE_H_
