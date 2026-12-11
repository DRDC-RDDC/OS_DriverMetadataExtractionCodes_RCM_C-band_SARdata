/*! \file cmsg_line_data.h
    \brief  Message Line Data Array Class
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    The CMsgLineData is a class used to store an array of pointers pointing to the beginning of each data field in
    a message line.
    
    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef CMSG_LINE_DATA_H_
#define CMSG_LINE_DATA_H_

/****************************************/
/*! \class CMsgLineData
    \brief Message Line Data Array Class

    Class used to store the message line data with a variable indicating how many data fields it contains for quick
    data retrieving.
*/
/****************************************/

class CMsgLineData {

public:

  int m_nItem;        //!< Number of data fields in array
  char ** m_ppData;   //!< Pointer to a char pointer array storing data fields locations
  
  //! Constructor
  /** Allocates a nItem Data Array */
  CMsgLineData( int nItem ) { m_nItem = nItem; m_ppData = new char * [nItem]; for ( int i=0 ; i<nItem ; i++ ) { m_ppData[i] = NULL; } };

  //! Destructor
  /** Deletes the allocated Data Array */
  ~CMsgLineData( ) { delete []m_ppData; };
};

#endif // CMSG_LINE_DATA_H_
