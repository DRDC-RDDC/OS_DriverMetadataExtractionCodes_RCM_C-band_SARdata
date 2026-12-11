This is DRDC Ottawa Research Centre's (ORC) GDAL driver to support OTH-Gold vector format.
It consists of the following files:
cmsg.cpp,
cmsg.h,
cmsg_line.h,
cmsg_line_data.h,
cmsg_line_list.cpp,
cmsg_line_list.h,
cmsg_pdata.cpp,
cmsg_pdata.h,
cmsg_pdata_list.cpp,
cmsg_pdata_list.h,
cmsg_types.h,
miscfct.cpp,
miscfct.h,
ogrothgolddatasource.cpp,
ogrothgolddriver.cpp,
ogrothgoldlayer.cpp,
ogr_othgold.h,
OTH.cpp,
OTH.h
CMakeLists.txt

Perform the followings in C:\vcpkg\buildtrees\gdal\src\v3.12.1\ogr\ogrsf_frmts\
i. Add the following line in ogrsf_frmts.h line 789:
    void CPL_DLL RegisterOGROTHGold();
ii. Add the following line in CMakeLists.txt line 152:
   ogr_dependent_driver(othgold "OTHGOLD" "OGR_ENABLE_DRIVER_OTHGOLD")
iii. Add the following lines to generic\ogrregisterall.cpp line 248:
   #ifdef OTHGOLD_ENABLED
       RegisterOGROTHGold();
   #endif
