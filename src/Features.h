#ifndef PHP_GEODESK_FEATURES_H
#define PHP_GEODESK_FEATURES_H

#include <phpcpp.h>
#include <geodesk/geodesk.h>
#include <memory>

namespace GeoDesk {

class Features : public Php::Base
{
private:
    std::shared_ptr<geodesk::Features> features_;
    
public:
    Features();
    Features(const std::string& path);
    virtual ~Features();
    
    // Регистрация класса в PHP
    static void registerClass(Php::Namespace& ns);
    
    // Методы PHP
    Php::Value query(Php::Parameters& params);
    Php::Value __construct(Php::Parameters& params);
};

} // namespace GeoDesk

#endif

