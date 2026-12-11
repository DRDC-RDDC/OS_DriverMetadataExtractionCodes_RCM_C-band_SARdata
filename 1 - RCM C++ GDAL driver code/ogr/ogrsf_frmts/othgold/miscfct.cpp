/*! \file miscfct.cpp
    \brief  Collection of various programing tools
    \author David Legault\n
            Vantage Point International Inc\n
            http://www.vantpoint.com\n
            email: dlegault@vantpoint.com
    
    Collection of programing tools such as functions to read text files, etc.

    © Her majesty the Queen in right of Canada as represented by the Minister of National Defence, 2005.
*/

#include <stdio.h>

/****************************************/
/*! \fn char * readFile( const char * filename )
    \brief Function reads a whole file into a \b char buffer
    \param filename filename to be read
    \return returns char buffer pointer or NULL if read fails
*/
/****************************************/

char * readFile( const char * filename ) {

  //Ouvrir le fichier, read en mode binaire
  FILE * file;

  // Open file in binary mode and read
  
  if ( ( file = fopen( filename, "rb" ) ) == NULL ) return NULL;
    
  // Seek End of file
  if ( fseek( file, 0, SEEK_END ) ) return NULL;
  
  // Read pointer location, because pointer is at the end, results into file size
  unsigned long size = ftell( file );
     
  // Get back to file beginning
  if ( fseek( file, 0, SEEK_SET ) ) return NULL;
  
  // make data container for file contents
  char * fileContents = new char[ size + 1 ];
  
  // Null terminate the string
  fileContents[ size ] = 0;
  
  // read the file, fails, destroy memory and return NULL
  if ( fread( fileContents, 1, size, file ) != size )
  {
    delete fileContents;
    return NULL;
  }
  
  // close file
  fclose( file );
  
  file = NULL;
  
  // return memory block containing file data
  return fileContents;
}
