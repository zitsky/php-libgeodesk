#include "Relation.h"
#include <geodesk/geodesk.h>
#include <new>
#include <set>
#include <string>

namespace GeoDesk {

Relation::Relation()
{
}

Relation::Relation(const geodesk::Relation& relation, std::shared_ptr<geodesk::Features> features)
    : Feature(relation, features)
{
}

Relation::~Relation()
{
}

void Relation::registerClass(Php::Namespace& ns)
{
    Php::Class<Relation> relationClass("Relation");
    
    relationClass.method<&Relation::members>("members", {
        Php::ByVal("query", Php::Type::String, false)
    });
    
    relationClass.method<&Relation::roles>("roles");
    
    ns.add(relationClass);
}

Php::Value Relation::members(Php::Parameters& params)
{
    if (!feature_) {
        throw Php::Exception("Relation not initialized");
    }
    if (!features_) {
        throw Php::Exception("Features not available");
    }
    
    const geodesk::Relation& rel = static_cast<const geodesk::Relation&>(getFeature());
    
    std::string queryStr = params.size() > 0 ? params[0].stringValue() : "";
    auto members = queryStr.empty()
        ? rel.members()
        : rel.members(queryStr.c_str());
    
    Php::Value result;
    int index = 0;
    for (geodesk::Feature member : members)
    {
        Php::Value memberData;

        if (member.isRelation())
        {
            Php::Object relObj("Zitsky\\GeoDesk\\Relation");
            auto* base = relObj.implementation();
            auto* relImpl = dynamic_cast<Relation*>(base);
            if (relImpl)
            {
                relImpl->init(static_cast<const geodesk::Relation&>(member), features_);
            }
            memberData["feature"] = relObj;
        }
        else
        {
            Php::Object featObj("Zitsky\\GeoDesk\\Feature");
            auto* base = featObj.implementation();
            auto* featImpl = dynamic_cast<Feature*>(base);
            if (featImpl) featImpl->init(member, features_);
            memberData["feature"] = featObj;
        }
        // роль для участника можно получить через Feature::role()
        memberData["role"] = static_cast<std::string>(member.role());
        result[index++] = memberData;
    }
    return result;
}

Php::Value Relation::roles()
{
    if (!feature_) {
        throw Php::Exception("Relation not initialized");
    }
    if (!features_) {
        throw Php::Exception("Features not available");
    }
    
    // Возвращаем массив всех уникальных ролей участников
    const geodesk::Relation& rel = static_cast<const geodesk::Relation&>(getFeature());
    auto members = rel.members();
    
    Php::Value result;
    std::set<std::string> uniqueRoles;
    for (geodesk::Feature member : members)
    {
        std::string role = static_cast<std::string>(member.role());
        if (!role.empty()) {
            uniqueRoles.insert(role);
        }
    }
    
    int index = 0;
    for (const auto& role : uniqueRoles) {
        result[index++] = role;
    }
    return result;
}

} // namespace GeoDesk

