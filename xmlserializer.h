#ifndef XMLSERIALIZER_H
#define XMLSERIALIZER_H

#include "task.h"
#include <string>
#include <vector>

class XmlSerializer
{
public:
    // Static utility classes shouldn't be instantiated.
    // delete the constructor so no one can do: XmlSerializer mySerializer;
    XmlSerializer() = delete;

    static bool serialize(const std::string& filename, const std::vector<Task>& tasks);
    static bool deserialize(const std::string& filename, std::vector<Task>& outTasks);
};

#endif // XMLSERIALIZER_H
