#include "Feature.h"
#include "Query.h"
#include "Relation.h"
#include <geodesk/geodesk.h>
#include <sstream>
#include <new>

namespace GeoDesk {

Feature::Feature()
    : features_(), feature_()
{}

Feature::Feature(const geodesk::Feature& feature, std::shared_ptr<geodesk::Features> features)
    : features_(std::move(features)),
      feature_(std::make_unique<geodesk::Feature>(feature))
{
}

Feature::~Feature()
{
}

void Feature::init(const geodesk::Feature& feature,
                   std::shared_ptr<geodesk::Features> features)
{
    features_ = std::move(features);
    feature_  = std::make_unique<geodesk::Feature>(feature);
}

void Feature::registerClass(Php::Namespace& ns)
{
    Php::Class<Feature> featureClass("Feature");
    
    featureClass.method<&Feature::tag>("tag", {
        Php::ByVal("key", Php::Type::String)
    });
    
    featureClass.method<&Feature::tags>("tags");
    featureClass.method<&Feature::id>("id");
    featureClass.method<&Feature::type>("type");
    featureClass.method<&Feature::nodes>("nodes", {
        Php::ByVal("query", Php::Type::String, false)
    });
    featureClass.method<&Feature::parents>("parents", {
        Php::ByVal("query", Php::Type::String, false)
    });
    featureClass.method<&Feature::geometry>("geometry");
    featureClass.method<&Feature::length>("length");
    featureClass.method<&Feature::area>("area");
    featureClass.method<&Feature::lon>("lon");
    featureClass.method<&Feature::lat>("lat");
    featureClass.method<&Feature::bounds>("bounds");
    
    ns.add(featureClass);
}

Php::Value Feature::tag(Php::Parameters& params)
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    std::string key = params[0];
    auto tagValue = (*feature_)[key];
    std::string value = static_cast<std::string>(tagValue);
    if (value.empty()) {
        return Php::Value();
    }
    return value;
}

Php::Value Feature::tags()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    Php::Value result;
    for (geodesk::Tag tag : feature_->tags())
    {
        // Tag::key()/value() неявно приводятся к std::string
        std::string key = static_cast<std::string>(tag.key());
        std::string val = static_cast<std::string>(tag.value());
        result[key] = val;
    }
    return result;
}

Php::Value Feature::id()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    return static_cast<int64_t>(feature_->id());
}

Php::Value Feature::type()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    char typeChar = '?';
    if (feature_->isNode())      typeChar = 'n';
    else if (feature_->isWay())  typeChar = 'w';
    else if (feature_->isRelation()) typeChar = 'r';
    else if (feature_->isArea()) typeChar = 'a';
    
    return std::string(1, typeChar);
}

Php::Value Feature::nodes(Php::Parameters& params)
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    if (!features_) {
        throw Php::Exception("Features not available");
    }
    
    std::string queryStr = params.size() > 0 ? params[0].stringValue() : "";
    auto nodes = queryStr.empty()
        ? feature_->nodes()
        : feature_->nodes(queryStr.c_str());
    
    Php::Value result;
    int index = 0;
    for (geodesk::Feature node : nodes) {
        Php::Object nodeObj("Zitsky\\GeoDesk\\Feature");
        auto* base = nodeObj.implementation();
        auto* nodeImpl = dynamic_cast<Feature*>(base);
        if (nodeImpl) nodeImpl->init(node, features_);
        result[index++] = nodeObj;
    }
    return result;
}

Php::Value Feature::parents(Php::Parameters& params)
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    if (!features_) {
        throw Php::Exception("Features not available");
    }
    
    std::string queryStr = params.size() > 0 ? params[0].stringValue() : "";
    auto parents = queryStr.empty()
        ? feature_->parents()
        : feature_->parents(queryStr.c_str());
    
    Php::Value result;
    int index = 0;
    for (geodesk::Feature parent : parents)
    {
        if (parent.isRelation()) {
            Php::Object relObj("Zitsky\\GeoDesk\\Relation");
            auto* base = relObj.implementation();
            auto* relImpl = dynamic_cast<Relation*>(base);
            if (relImpl)
            {
                relImpl->init(static_cast<const geodesk::Relation&>(parent), features_);
            }
            result[index++] = relObj;
        } else {
            Php::Object featObj("Zitsky\\GeoDesk\\Feature");
            auto* base = featObj.implementation();
            auto* featImpl = dynamic_cast<Feature*>(base);
            if (featImpl) featImpl->init(parent, features_);
            result[index++] = featObj;
        }
    }
    return result;
}

Php::Value Feature::geometry()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    
    Php::Value result;
    
    // Для Node - возвращаем точку
    if (feature_->isNode()) {
        result["type"] = "point";
        result["lon"] = feature_->lon();
        result["lat"] = feature_->lat();
        return result;
    }
    
    // Для Way - возвращаем линию из узлов
    if (feature_->isWay()) {
        result["type"] = feature_->isArea() ? "polygon" : "linestring";
        Php::Value coords;
        int index = 0;
        
        // Получаем все узлы Way
        auto nodes = feature_->nodes();
        for (geodesk::Feature node : nodes) {
            Php::Value p;
            p["lon"] = node.lon();
            p["lat"] = node.lat();
            coords[index++] = p;
        }
        
        // Если это полигон, оборачиваем в массив массивов
        if (feature_->isArea()) {
            Php::Value rings;
            rings[0] = coords;
            result["coordinates"] = rings;
        } else {
            result["coordinates"] = coords;
        }
        return result;
    }
    
    // Для Relation - возвращаем null (слишком сложно строить геометрию из members)
    if (feature_->isRelation()) {
        return Php::Value();
    }
    
    return Php::Value();
}

Php::Value Feature::length()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    return feature_->length();
}

Php::Value Feature::area()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    return feature_->area();
}

Php::Value Feature::lon()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    if (feature_->isNode()) {
        return feature_->lon();
    }
    return Php::Value();
}

Php::Value Feature::lat()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    if (feature_->isNode()) {
        return feature_->lat();
    }
    return Php::Value();
}

Php::Value Feature::bounds()
{
    if (!feature_) {
        throw Php::Exception("Feature not initialized");
    }
    auto bbox = feature_->bounds();
    Php::Value result;
    result["min_lon"] = bbox.minLon();
    result["min_lat"] = bbox.minLat();
    result["max_lon"] = bbox.maxLon();
    result["max_lat"] = bbox.maxLat();
    return result;
}

} // namespace GeoDesk

