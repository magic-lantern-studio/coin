# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this source file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

# Compiles the classes. They can be used with Java 8 or later.
function(run)
  execute_process(COMMAND ${ARGV} RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE output)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "${output}")
  endif()
endfunction()

# Files of nodes which do not exist any more must not stay.
file(REMOVE_RECURSE ${OUTPUT}/generated ${OUTPUT}/classes)
file(MAKE_DIRECTORY ${OUTPUT}/generated ${OUTPUT}/classes)
run(${JAVA} ${GENERATOR} ${TABLE} ${SOURCE}/org/web3d/x3d/sai ${OUTPUT}/generated)
file(GLOB_RECURSE files ${SOURCE}/com/*.java ${SOURCE}/org/*.java ${OUTPUT}/generated/*.java)
string(REPLACE ";" "\"\n\"" list "${files}")
file(WRITE ${OUTPUT}/files.txt "\"${list}\"\n")
run(${JAVAC} --release 8 -Xlint:-options -encoding UTF-8 -d ${OUTPUT}/classes @${OUTPUT}/files.txt)
# Applications find the class for browsers, and the library, in these.
file(COPY ${SOURCE}/x3d.properties DESTINATION ${OUTPUT}/classes)
file(WRITE ${OUTPUT}/classes/com/wizzerworks/coin/x3d/coin.properties "library=${LIBRARY}\n")
run(${JAR} cf ${FILE} -C ${OUTPUT}/classes .)
