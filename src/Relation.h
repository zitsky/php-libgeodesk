#ifndef PHP_GEODESK_RELATION_H
#define PHP_GEODESK_RELATION_H

#include <phpcpp.h>
#include "Feature.h"
#include <geodesk/geodesk.h>
#include <memory>

namespace GeoDesk {

class Relation : public Feature
{
public:
    Relation();
    Relation(const geodesk::Relation& relation, std::shared_ptr<geodesk::Features> features);
    virtual ~Relation();
    
    // Инициализация уже созданного PHP-объекта
    void init(const geodesk::Relation& relation, std::shared_ptr<geodesk::Features> features)
    {
        Feature::init(relation, std::move(features));
    }
    
    // Регистрация класса в PHP
    static void registerClass(Php::Namespace& ns);
    
    // Методы PHP
    Php::Value members(Php::Parameters& params);
    Php::Value roles();
};

} // namespace GeoDesk

#endif

