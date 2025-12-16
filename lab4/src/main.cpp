#include "core/exceptions.h"
#include "core/sound_processor.h"
#include <iostream>

int main(int argc, char *argv[]) {
  try {
    SoundProcessor processor(argc, argv);
    processor.run();
    return 0;
  } catch (const CmdlineException &e) {
    std::cerr << "Command line error: " << e.what() << std::endl;
    return 1;
  } catch (const IoException &e) {
    std::cerr << "I/O error: " << e.what() << std::endl;
    return 2;
  } catch (const UnsupportedFormatException &e) {
    std::cerr << "Format error: " << e.what() << std::endl;
    return 3;
  } catch (const ConfigException &e) {
    std::cerr << "Configuration error: " << e.what() << std::endl;
    return 4;
  } catch (const ProcessingException &e) {
    std::cerr << "Processing error: " << e.what() << std::endl;
    return 5;
  } catch (const std::exception &e) {
    std::cerr << "Unknown error: " << e.what() << std::endl;
    return -1;
  }
}