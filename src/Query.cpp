#include "Query.h"
#include "Feature.h"
#include "Relation.h"
#include <geodesk/geodesk.h>

namespace GeoDesk {

Query::Query()
{
}

Query::Query(const geodesk::FeaturesBase<geodesk::Feature>& view,
             std::shared_ptr<geodesk::Features> features)
    : view_(view), features_(std::move(features))
{
}

void Query::init(const geodesk::FeaturesBase<geodesk::Feature>& view,
                 std::shared_ptr<geodesk::Features> features)
{
    view_ = view;
    features_ = std::move(features);
}

Query::~Query() = default;

void Query::registerClass(Php::Namespace& ns)
{
    Php::Class<Query> queryClass("Query");

    queryClass.method<&Query::one>("one");
    queryClass.method<&Query::first>("first");
    queryClass.method<&Query::count>("count");
    queryClass.method<&Query::toArray>("toArray");
    queryClass.method<&Query::within>("within", {
        Php::ByVal("feature", "Zitsky\\GeoDesk\\Feature")
    });
    queryClass.method<&Query::maxMetersFromLonLat>("maxMetersFromLonLat", {
        Php::ByVal("meters", Php::Type::Float),
        Php::ByVal("lon", Php::Type::Float),
        Php::ByVal("lat", Php::Type::Float)
    });

    // Реализация IteratorAggregate для foreach
    // Регистрируем метод getIterator - PHP автоматически определит, что класс реализует IteratorAggregate
    queryClass.method<&Query::getIterator>("getIterator");
    // Примечание: не регистрируем implements("IteratorAggregate") явно, так как это встроенный интерфейс PHP
    // и PHP-CPP не может его найти во время регистрации класса. PHP автоматически определит реализацию
    // интерфейса по наличию метода getIterator().

    ns.add(queryClass);
}

// Вспомогательный хелпер для упаковки geodesk::Feature в PHP-объект
static Php::Value wrapFeature(const geodesk::Feature& feature,
                              const std::shared_ptr<geodesk::Features>& features)
{
    if (feature.isRelation())
    {
        Php::Object relObj("Zitsky\\GeoDesk\\Relation");
        auto* base = relObj.implementation();
        auto* relImpl = dynamic_cast<Relation*>(base);
        if (relImpl)
        {
            relImpl->init(static_cast<const geodesk::Relation&>(feature), features);
        }
        return relObj;
    }

    Php::Object featObj("Zitsky\\GeoDesk\\Feature");
    auto* base = featObj.implementation();
    auto* featImpl = dynamic_cast<Feature*>(base);
    if (featImpl)
    {
        featImpl->init(feature, features);
    }
    return featObj;
}

Php::Value Query::one()
{
    if (!view_) {
        throw Php::Exception("Query not initialized");
    }
    std::optional<geodesk::Feature> opt = view_->one();
    if (!opt) return Php::Value();
    return wrapFeature(*opt, features_);
}

Php::Value Query::first()
{
    if (!view_) {
        throw Php::Exception("Query not initialized");
    }
    std::optional<geodesk::Feature> opt = view_->first();
    if (!opt) return Php::Value();
    return wrapFeature(*opt, features_);
}

Php::Value Query::count()
{
    if (!view_) {
        return 0;
    }
    return static_cast<int64_t>(view_->count());
}

Php::Value Query::toArray()
{
    if (!view_) {
        return Php::Value();
    }
    Php::Value result;
    int index = 0;
    for (geodesk::Feature f : *view_)
    {
        result[index++] = wrapFeature(f, features_);
    }
    return result;
}

Php::Value Query::within(Php::Parameters& params)
{
    if (!view_) {
        throw Php::Exception("Query not initialized");
    }
    Php::Object featureObj = params[0];
    auto* base = featureObj.implementation();
    auto* feature = dynamic_cast<Feature*>(base);
    if (!feature)
    {
        throw Php::Exception("Invalid Feature object");
    }

    auto withinView = view_->within(feature->getFeature());
    Php::Object queryObj("Zitsky\\GeoDesk\\Query");
    auto* qBase = queryObj.implementation();
    auto* queryImpl = dynamic_cast<Query*>(qBase);
    if (queryImpl)
    {
        queryImpl->init(withinView, features_);
    }
    return queryObj;
}

Php::Value Query::maxMetersFromLonLat(Php::Parameters& params)
{
    if (!view_) {
        throw Php::Exception("Query not initialized");
    }
    double meters = params[0].floatValue();
    double lon    = params[1].floatValue();
    double lat    = params[2].floatValue();

    auto distanceView = view_->maxMetersFromLonLat(meters, lon, lat);
    Php::Object queryObj("Zitsky\\GeoDesk\\Query");
    auto* qBase = queryObj.implementation();
    auto* queryImpl = dynamic_cast<Query*>(qBase);
    if (queryImpl)
    {
        queryImpl->init(distanceView, features_);
    }
    return queryObj;
}

Php::Value Query::getIterator()
{
    // Для IteratorAggregate возвращаем массив, по которому PHP будет итерироваться
    return toArray();
}

} // namespace GeoDesk

