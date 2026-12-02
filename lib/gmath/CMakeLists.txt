# set all variables

set(INCDIR ${CMAKE_SOURCE_DIR}/include)
set(LIBINCDIR ${INCDIR}/lib)
set(GMATHINCDIR ${LIBINCDIR}/gmath)

file(GLOB_RECURSE GMATHSRCS *.cpp *.c)
file(GLOB_RECURSE GMATHINCS CONFIGURE_DEPENDS ${GMATHINCDIR}/*.h)

source_group(TREE ${CMAKE_SOURCE_DIR}/lib/gmath PREFIX "src" FILES ${GMATHSRCS})
source_group(TREE ${GMATHINCDIR} PREFIX "include\\gmath" FILES ${GMATHINCS})

# File for GLAD library
add_library(gmath STATIC matrix2.c matrix3.c matrix4.c vector2.c vector3.c vector4.c transforms.c util.c)

# include directory
target_include_directories(gmath PRIVATE ${INCDIR})
target_include_directories(gmath PRIVATE ${LIBINCDIR})
target_include_directories(gmath PRIVATE ${GMATHINCDIR})

install(TARGETS gmath RUNTIME DESTINATION bin LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)