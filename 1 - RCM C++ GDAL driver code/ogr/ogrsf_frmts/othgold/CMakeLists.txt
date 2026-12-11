add_gdal_driver(TARGET ogr_OTHGOLD
                SOURCES
                    ogrothgolddriver.cpp
                    ogrothgolddatasource.cpp
                    ogrothgoldlayer.cpp
                    cmsg.cpp
                    cmsg_line_list.cpp
                    cmsg_pdata.cpp
                    cmsg_pdata_list.cpp
                    miscfct.cpp
                    OTH.cpp
                BUILTIN
                NO_CXX_WFLAGS_EFFCXX
                NO_WFLAG_OLD_STYLE_CAST
)
if(NOT TARGET ogr_OTHGOLD)
    return()
endif()

gdal_standard_includes(ogr_OTHGOLD)
