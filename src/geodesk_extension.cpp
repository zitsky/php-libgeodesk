#include <phpcpp.h>
#include "Features.h"
#include "Feature.h"
#include "Relation.h"
#include "Query.h"

/**
 *  Функция инициализации модуля
 */
extern "C" {
    PHPCPP_EXPORT void *get_module() {
        // Создать статический экземпляр объекта модуля
        static Php::Extension extension("libgeodesk", "1.0.0");
        
        // Создать namespace Zitsky
        Php::Namespace zitskyNamespace("Zitsky");
        
        // Создать вложенный namespace GeoDesk внутри Zitsky
        Php::Namespace geodeskNamespace("GeoDesk");
        
        // Регистрация классов в namespace GeoDesk
        // Важно: регистрируем Query последним, так как он реализует IteratorAggregate
        GeoDesk::Features::registerClass(geodeskNamespace);
        GeoDesk::Feature::registerClass(geodeskNamespace);
        GeoDesk::Relation::registerClass(geodeskNamespace);
        GeoDesk::Query::registerClass(geodeskNamespace);
        
        // Добавить GeoDesk в Zitsky
        zitskyNamespace.add(std::move(geodeskNamespace));
        
        // Добавить namespace Zitsky в расширение
        extension.add(std::move(zitskyNamespace));
        
        // Возвратить указатель на модуль
        return extension.module();
    }
}

