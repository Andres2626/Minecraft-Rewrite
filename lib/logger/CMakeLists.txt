# set all variables

set(INCDIR ${CMAKE_SOURCE_DIR}/include)
set(LIBINCDIR ${INCDIR}/lib)
set(LOGGERINCDIR ${LIBINCDIR}/logger)

file(GLOB_RECURSE LOGGERSRCS *.cpp *.c)
file(GLOB_RECURSE LOGGERINCS CONFIGURE_DEPENDS ${LOGGERINCDIR}/*.h)

source_group(TREE ${CMAKE_SOURCE_DIR}/lib/logger PREFIX "src" FILES ${LOGGERSRCS})
source_group(TREE ${LOGGERINCDIR} PREFIX "include\\logger" FILES ${LOGGERINCS})

add_library(logger STATIC ${LOGGERSRCS})

# include directory
target_include_directories(logger PRIVATE ${INCDIR})
target_include_directories(logger PRIVATE ${LIBINCDIR})
target_include_directories(logger PRIVATE ${LOGGERINCDIR})

install(TARGETS logger RUNTIME DESTINATION bin LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)