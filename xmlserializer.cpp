#include "xmlserializer.h"
#include <string>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QFile>

bool XmlSerializer::serialize(const std::string& filename, const std::vector<Task>& tasks) {
    // Creates the file object and opens it in write only. If the file doesn't exist then Qt creates
    // it and if it doesn't then Qt wipes it.
    QFile file(QString::fromStdString(filename));
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    // Writer wraps around the file and handels the character encoding.
    QXmlStreamWriter writer(&file);
    writer.setAutoFormatting(true);

    // Writes the metadata <?xml version="1.0.....
    writer.writeStartDocument();

    // Writes the opening container tag.
    writer.writeStartElement("Tasks");

    // Writes in every task in the vector and ends the elements and document.
    for (const auto& task : tasks) {
        writer.writeStartElement("Task");
        writer.writeAttribute("Id", QString::number(task.get_id()));
        writer.writeAttribute("Status", task.get_status() ? "true" : "false");
        writer.writeTextElement("Title", task.get_title());
        writer.writeTextElement("Description", task.get_description());
        writer.writeEndElement();
    }
    writer.writeEndElement();
    writer.writeEndDocument();

    return true;
}

bool XmlSerializer::deserialize(const std::string& filename, std::vector<Task>& outTasks) {
    QFile file(QString::fromStdString(filename));
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

    QXmlStreamReader reader(&file);
    outTasks.clear();

    // iterating through the file token by token.
    while(reader.readNextStartElement()) {
        // only runs if there is a StartElement named Task.
        if(reader.name() == "Task") {
            QXmlStreamAttributes attrs = reader.attributes();

            int id { attrs.value("Id").toInt() };
            bool status { (attrs.value("Status") == "true") };
            std::string title;
            std::string description;

            while(reader.readNextStartElement()) {
                QString tagName = reader.name().toString();

                if(tagName == "Title") {
                    title = reader.readElementText().toStdString();
                } else if(tagName == "Description") {
                    description = reader.readElementText().toStdString();
                } else {
                    reader.skipCurrentElement();
                }
            }
            outTasks.emplace_back(id, title, description, status);
        }
    }
    if (reader.hasError()) {
        // do error handling
        return false;
    }
    return true ;
}
