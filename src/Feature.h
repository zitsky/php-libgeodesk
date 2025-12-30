#ifndef PHP_GEODESK_FEATURE_H
#define PHP_GEODESK_FEATURE_H

#include <phpcpp.h>
#include <geodesk/geodesk.h>
#include <memory>

namespace GeoDesk {

class Feature : public Php::Base
{
protected:
    // Храним ссылку на коллецию и конкретный Feature через умный указатель,
    // чтобы можно было создавать PHP-объекты с дефолтным конструктором
    std::shared_ptr<geodesk::Features> features_;
    std::unique_ptr<geodesk::Feature> feature_;
    
public:
    Feature();
    Feature(const geodesk::Feature& feature, std::shared_ptr<geodesk::Features> features);
    virtual ~Feature();

    // Инициализация уже созданного PHP-объекта
    void init(const geodesk::Feature& feature, std::shared_ptr<geodesk::Features> features);
    
    // Регистрация класса в PHP
    static void registerClass(Php::Namespace& ns);
    
    // Методы PHP
    Php::Value tag(Php::Parameters& params);
    Php::Value tags();
    Php::Value id();
    Php::Value type();
    Php::Value nodes(Php::Parameters& params);
    Php::Value parents(Php::Parameters& params);
    Php::Value geometry();
    Php::Value length();
    Php::Value area();
    Php::Value lon();
    Php::Value lat();
    Php::Value bounds();
    
    // Получить внутренний объект
    const geodesk::Feature& getFeature() const { return *feature_; }
};

} // namespace GeoDesk

#endif

