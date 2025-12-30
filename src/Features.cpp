#include "Features.h"
#include "Feature.h"
#include "Query.h"
#include <geodesk/geodesk.h>
#include <new>

namespace GeoDesk {

Features::Features()
{
}

Features::Features(const std::string& path)
    : features_(std::make_shared<geodesk::Features>(path.c_str()))
{
}

Features::~Features()
{
}

void Features::registerClass(Php::Namespace& ns)
{
    Php::Class<Features> featuresClass("Features");
    
    featuresClass.method<&Features::__construct>("__construct", {
        Php::ByVal("path", Php::Type::String, false)
    });
    
    featuresClass.method<&Features::query>("query", {
        Php::ByVal("query", Php::Type::String)
    });
    
    ns.add(featuresClass);
}

Php::Value Features::__construct(Php::Parameters& params)
{
    if (params.size() > 0) {
        std::string path = params[0];
        features_ = std::make_shared<geodesk::Features>(path.c_str());
    }
    return nullptr;
}

Php::Value Features::query(Php::Parameters& params)
{
    if (!features_) {
        throw Php::Exception("Features not initialized. Call constructor with GOL path.");
    }
    
    std::string queryStr = params[0];
    auto view = (*features_)(queryStr.c_str());
    
    // Создать объект Query для возврата
    Php::Object queryObj("Zitsky\\GeoDesk\\Query");
    auto* base = queryObj.implementation();
    auto* queryImpl = dynamic_cast<Query*>(base);
    if (queryImpl)
    {
        queryImpl->init(view, features_);
    }
    return queryObj;
}

} // namespace GeoDesk

