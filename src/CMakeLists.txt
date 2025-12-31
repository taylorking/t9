
add_library(words INTERFACE) 
target_include_directories(words INTERFACE ".")

add_library(trie_node INTERFACE)
target_include_directories(trie_node INTERFACE ".")

add_library(debugging STATIC debug.cc) 
target_include_directories(debugging PRIVATE ".")

add_executable(duo duo.cc)
target_link_libraries(duo PRIVATE words debugging trie_node)
