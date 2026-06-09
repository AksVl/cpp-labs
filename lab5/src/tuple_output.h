#ifndef TUPLE_OUTPUT_H
#define TUPLE_OUTPUT_H

#include <ostream>
#include <tuple>

template <std::size_t... Index, typename Tuple, typename Ch, typename Tr>
void printBody(std::basic_ostream<Ch, Tr> &stream, Tuple const &tuple,
               std::index_sequence<Index...>) {
  ((stream << (Index == 0 ? "" : ", ") << std::get<Index>(tuple)), ...);
}

template <typename Ch, typename Tr, typename... Args>
std::basic_ostream<Ch, Tr> &operator<<(std::basic_ostream<Ch, Tr> &stream,
                                       std::tuple<Args...> const &t) {
  stream << "(";
  printBody(stream, t, std::index_sequence_for<Args...>{});
  stream << ")";
  return stream;
}

#endif
