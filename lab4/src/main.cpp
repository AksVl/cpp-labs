#include "core/exceptions.h"
#include "core/sound_processor.h"
#include <iostream>
#include <map>
#include <typeindex>

typedef struct exceptionReturnCode {
  int returnCode;
  std::string message;
} exceptionReturnCode;

int main(int argc, char *argv[]) {

  std::map<std::type_index, exceptionReturnCode> returnCodes;
  returnCodes[typeid(CmdlineException)] = {1, CMDLINE_EXCEPTION_MSG};
  returnCodes[typeid(IoException)] = {2, IO_EXCEPTION_MSG};
  returnCodes[typeid(UnsupportedFormatException)] = {
      3, UNSUPPORTED_FORMAT_EXCEPTION_MSG};
  returnCodes[typeid(ConfigException)] = {4, CONFIG_EXCEPTION_MSG};
  returnCodes[typeid(ProcessingException)] = {5, PROCESSING_EXCEPTION_MSG};

  try {
    SoundProcessor processor(argc, argv);
    processor.run();
    return 0;
  } catch (SoundProcessorException &e) {
    std::type_index eType = typeid(e);
    auto it = returnCodes.find(eType);
    if (it != returnCodes.end()) {
      std::cerr << it->second.message << e.what() << std::endl;
      return it->second.returnCode;
    }
  } catch (...) {
    std::cerr << UNKNOWN_EXCEPTION_MSG << std::endl;
    return -1;
  }
}