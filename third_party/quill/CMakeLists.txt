message(STATUS "Fetching Logging Library")

include(FetchContent)
FetchContent_Declare(
  quill
  GIT_REPOSITORY https://github.com/odygrd/quill.git
  GIT_TAG        v13.0.0     
) 

FetchContent_MakeAvailable(quill)

message(STATUS "Logging Library fetched")