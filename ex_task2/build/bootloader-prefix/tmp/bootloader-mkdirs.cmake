# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Espressif/frameworks/esp-idf-v5.3.1/components/bootloader/subproject"
  "D:/Repositorios/STR/ex_task2/build/bootloader"
  "D:/Repositorios/STR/ex_task2/build/bootloader-prefix"
  "D:/Repositorios/STR/ex_task2/build/bootloader-prefix/tmp"
  "D:/Repositorios/STR/ex_task2/build/bootloader-prefix/src/bootloader-stamp"
  "D:/Repositorios/STR/ex_task2/build/bootloader-prefix/src"
  "D:/Repositorios/STR/ex_task2/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/Repositorios/STR/ex_task2/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/Repositorios/STR/ex_task2/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
