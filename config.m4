dnl $Id$
dnl config.m4 for extension libgeodesk

dnl Comments in this file start with the string 'dnl'.
dnl Remove where necessary. This file will not work
dnl without editing.

dnl If your extension references something external, use with:

PHP_ARG_WITH(libgeodesk, for libgeodesk support,
dnl Make sure that the comment is aligned:
[  --with-libgeodesk             Include libgeodesk support])

dnl Otherwise use enable:

PHP_ARG_ENABLE(libgeodesk, whether to enable libgeodesk support,
dnl Make sure that the comment is aligned:
[  --enable-libgeodesk           Enable libgeodesk support])

if test "$PHP_LIBGEODESK" != "no"; then
  dnl Write more examples of tests here...

  dnl # --with-libgeodesk -> check with-path
  dnl SEARCH_PATH="/usr/local /usr"     # you might want to change this
  dnl SEARCH_FOR="/include/libgeodesk.h"  # you most likely want to change this
  dnl if test -r $PHP_LIBGEODESK/$SEARCH_FOR; then # path given as parameter
  dnl   LIBGEODESK_DIR=$PHP_LIBGEODESK
  dnl else # search default path list
  dnl   AC_MSG_CHECKING([for libgeodesk files in default path])
  dnl   for i in $SEARCH_PATH ; do
  dnl     if test -r $i/$SEARCH_FOR; then
  dnl       LIBGEODESK_DIR=$i
  dnl       AC_MSG_RESULT(found in $i)
  dnl     fi
  dnl   done
  dnl fi
  dnl
  dnl if test -z "$LIBGEODESK_DIR"; then
  dnl   AC_MSG_RESULT([not found])
  dnl   AC_MSG_ERROR([Please reinstall the libgeodesk distribution])
  dnl fi

  dnl # --with-libgeodesk -> add include path
  dnl PHP_ADD_INCLUDE($LIBGEODESK_DIR/include)

  dnl # --with-libgeodesk -> check for lib and symbol presence
  dnl LIBNAME=geodesk # you may want to change this
  dnl LIBSYMBOL=geodesk # you most likely want to change this

  dnl PHP_CHECK_LIBRARY($LIBNAME,$LIBSYMBOL,
  dnl [
  dnl   PHP_ADD_LIBRARY_WITH_PATH($LIBNAME, $LIBGEODESK_DIR/$PHP_LIBDIR, LIBGEODESK_SHARED_LIBADD)
  dnl   AC_DEFINE(HAVE_LIBGEODESKLIB,1,[ ])
  dnl ],[
  dnl   AC_MSG_ERROR([wrong libgeodesk lib version or lib not found])
  dnl ],[
  dnl   -L$LIBGEODESK_DIR/$PHP_LIBDIR -lm
  dnl ])
  dnl
  dnl PHP_SUBST(LIBGEODESK_SHARED_LIBADD)

  dnl Проверка C++ компилятора
  AC_PROG_CXX
  AC_LANG_CPLUSPLUS

  dnl Проверка версии PHP
  dnl PHP_VERSION_CHECK не всегда доступен в среде phpize, поэтому
  dnl простой способ — не проверять версию на этапе configure,
  dnl а полагаться на минимальную версию в package.xml/документации.
  dnl Если нужна жесткая проверка, её лучше делать в C-коде через PHP_VERSION_ID.


  dnl Проверка наличия PHP-CPP (из git submodule)
  AC_MSG_CHECKING([for PHP-CPP headers])
  PHP_CPP_INCLUDE=""
  PHP_CPP_INCLUDE_DIR=""
  
  dnl Проверяем в git submodule (phpcpp.h находится в корне репозитория PHP-CPP)
  dnl Также проверяем include/ директорию на случай если структура изменилась
  for i in "$srcdir/php-cpp" "$srcdir/../PHP-CPP"; do
    if test -f "$i/phpcpp.h"; then
      PHP_CPP_INCLUDE="$i"
      AC_MSG_RESULT([found in $i])
      break
    fi
  done
  
  if test -z "$PHP_CPP_INCLUDE"; then
    AC_MSG_ERROR([PHP-CPP headers not found. Please run: git submodule update --init --recursive])
  fi
  
  dnl Добавляем корневую директорию PHP-CPP для phpcpp.h
  PHP_ADD_INCLUDE($PHP_CPP_INCLUDE)
  
  dnl Добавляем include/ директорию для поддиректорий (phpcpp/visibility.h и т.д.)
  if test -d "$PHP_CPP_INCLUDE/include"; then
    PHP_ADD_INCLUDE($PHP_CPP_INCLUDE/include)
  fi

  dnl Проверка наличия libgeodesk (из git submodule)
  AC_MSG_CHECKING([for libgeodesk headers])
  GEODESK_INCLUDE=""
  
  dnl Проверяем в git submodule
  for i in "$srcdir/libgeodesk/include" "$srcdir/../libgeodesk/include" "/usr/local/include/geodesk" "/usr/include/geodesk"; do
    if test -f "$i/geodesk/geodesk.h"; then
      GEODESK_INCLUDE="$i"
      AC_MSG_RESULT([found in $i])
      break
    fi
  done
  
  if test -z "$GEODESK_INCLUDE"; then
    AC_MSG_ERROR([libgeodesk headers not found. Please run: git submodule update --init --recursive])
  fi
  
  PHP_ADD_INCLUDE($GEODESK_INCLUDE)
  
  dnl Добавить путь к gtl (Google Template Library)
  dnl gtl загружается CMake в build/_deps/gtl-src/include при сборке libgeodesk
  if test -d "$srcdir/libgeodesk/build/_deps/gtl-src/include"; then
    PHP_ADD_INCLUDE($srcdir/libgeodesk/build/_deps/gtl-src/include)
  fi

  dnl Флаги компилятора C++
  PHP_REQUIRE_CXX()
  
  dnl Добавить поддержку PIE/PIC (Position Independent Code/Executable)
  dnl Для shared libraries требуется position-independent code
  dnl PHP автоматически добавляет правильные флаги через libtool,
  dnl но явно указываем для надежности и совместимости
  if test "$ext_shared" = "yes"; then
    dnl Проверяем, какой флаг PIC поддерживает компилятор
    AC_MSG_CHECKING([for C++ compiler PIC flag])
    case "$host_os" in
      darwin*)
        dnl На macOS используется -fno-common (автоматически добавляется libtool)
        PIC_FLAG="-fPIC"
        ;;
      *)
        dnl На Linux и других системах используется -fPIC
        PIC_FLAG="-fPIC"
        ;;
    esac
    CXXFLAGS="$CXXFLAGS $PIC_FLAG"
    AC_MSG_RESULT([$PIC_FLAG])
  fi
  
  CXXFLAGS="$CXXFLAGS -std=c++20"

  dnl Исходные файлы расширения
  LIBGEODESK_SOURCES="src/geodesk_extension.cpp \
    src/Features.cpp \
    src/Feature.cpp \
    src/Relation.cpp \
    src/Query.cpp"
  
  dnl Исходные файлы PHP-CPP (компилируем напрямую)
  dnl Используем wildcard для автоматического поиска всех .cpp файлов
  PHP_CPP_ZEND_SOURCES=`find $srcdir/php-cpp/zend -name "*.cpp" | sed "s|^$srcdir/||" | tr '\n' ' '`
  PHP_CPP_COMMON_SOURCES=`find $srcdir/php-cpp/common -name "*.cpp" | sed "s|^$srcdir/||" | tr '\n' ' '`
  PHP_CPP_SOURCES="$PHP_CPP_ZEND_SOURCES $PHP_CPP_COMMON_SOURCES"
  
  dnl Исходные файлы libgeodesk (компилируем напрямую)
  GEODESK_SOURCES=`find $srcdir/libgeodesk/src -name "*.cpp" 2>/dev/null | sed "s|^$srcdir/||" | tr '\n' ' '`
  
  dnl Объединяем все исходные файлы
  ALL_SOURCES="$LIBGEODESK_SOURCES $PHP_CPP_SOURCES $GEODESK_SOURCES"
  
  dnl Исходные файлы
  dnl Добавляем флаги для PHP-CPP: BUILDING_PHPCPP
  dnl Не используем -fvisibility=hidden, так как он скрывает необходимые символы PHP-CPP (phpcpp_globals и др.)
  PHP_NEW_EXTENSION(libgeodesk,
    $ALL_SOURCES,
    $ext_shared,,
    -std=c++20 -Wall -DBUILDING_PHPCPP)

  dnl Добавить директорию исходников
  PHP_ADD_INCLUDE($srcdir/src)
  
  dnl Добавить директорию исходников libgeodesk
  PHP_ADD_INCLUDE($srcdir/libgeodesk/src)

  dnl Определения
  AC_DEFINE(HAVE_LIBGEODESK, 1, [Whether you have libgeodesk])
fi

