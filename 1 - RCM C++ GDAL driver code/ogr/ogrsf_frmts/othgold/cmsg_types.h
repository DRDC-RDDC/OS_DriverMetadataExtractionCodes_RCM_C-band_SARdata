/*! \file cmsg_types.h
    \brief CMSG_TYPE unique ID enumeration
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    File contains the declaration of the CMSG_TYPE enum used as unique ID for each SET message lines in a CMsg object.

    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#ifndef MSG_TYPES_H_
#define MSG_TYPES_H_

/****************************************/
/*! \enum CMSG_TYPE
    \brief Enumeration of all the recognized OTH Line SETs

    Add/Remove any of these sets to adjust what the parser will keep when parsing OTH Messages

    Refer to CMsg::GetMsgType() to complete the association between these values and the recognition string for each
    SET to be recognized
*/
/****************************************/

enum CMSG_TYPE {

  MSGID,
  DEL,
  DLOB,
  DPOS,
  MRG,
  CTC,
  POS,
  XPOS,
  RAD,
  RADB,
  EOB,
  RMKS,
  SIGNA,
  SIGAM,
  MODEG,
  PRSNL,
  EQPT,
  POW,
  REFUG,
  ENGAG,
  LOB,
  GOB,
  UIC,
  PAIR,
  PCRFT,
  RIG,
  ARR,
  DEP,
  DES,
  RTD,
  ENDAT,
  ERROR
};

#endif // MSG_TYPES_H_
