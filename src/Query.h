#ifndef PHP_GEODESK_QUERY_H
#define PHP_GEODESK_QUERY_H

#include <phpcpp.h>
#include <geodesk/geodesk.h>
#include <memory>
#include <optional>

namespace GeoDesk {

class Query : public Php::Base
{
private:
    // В libgeodesk 2.x нет вложенного Features::Query, для представления
    // результата запроса используем FeaturesBase<Feature>
    // Используем optional, так как FeaturesBase не имеет конструктора по умолчанию
    std::optional<geodesk::FeaturesBase<geodesk::Feature>> view_;
    std::shared_ptr<geodesk::Features> features_;
    
public:
    Query();
    Query(const geodesk::FeaturesBase<geodesk::Feature>& view,
          std::shared_ptr<geodesk::Features> features);
    virtual ~Query();
    
    // Инициализация уже созданного PHP-объекта
    void init(const geodesk::FeaturesBase<geodesk::Feature>& view,
              std::shared_ptr<geodesk::Features> features);
    
    // Регистрация класса в PHP
    static void registerClass(Php::Namespace& ns);
    
    // Методы PHP
    Php::Value one();
    Php::Value first();
    Php::Value count();
    Php::Value toArray();
    Php::Value within(Php::Parameters& params);
    Php::Value maxMetersFromLonLat(Php::Parameters& params);
    
    // Итератор для foreach
    Php::Value getIterator();
    
    // Получить внутренний объект
    const geodesk::FeaturesBase<geodesk::Feature>& getView() const { return *view_; }
};

} // namespace GeoDesk

#endif

