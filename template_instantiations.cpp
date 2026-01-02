// template_instantiations.cpp
#include "json_parser.h"
#include "document.h"
#include "collection.h"
#include "HashMap.h"
#include "database.h"
#include <mutex>

// Теперь все типы полностью определены, можно делать явные инстанциации
template class HashMap<std::string, std::string>;
template class HashMap<std::string, Document>;
template class HashMap<std::string, Collection*>;
template class HashMap<std::string, Database*>;
template class HashMap<std::string, std::mutex*>;
template class HashMap<std::string, JsonValue>;

template class Vector<std::string>;
template class Vector<Document>;
template class Vector<std::pair<std::string, JsonValue>>;
template class Vector<std::pair<std::string, Document>>;