#ifdef NDEBUG
#undef NDEBUG // Keep assertions active in releasedbg.
#endif
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <variant>
#include <vector>
#include "ChargenFooterCompatibility.h"
#include "Preferences.h"
#include "ClothingCompatibility.h"

struct Object;
struct Value {
    using Data = std::variant<std::monostate, bool, std::int32_t, std::uint32_t, double, std::string, std::shared_ptr<Object>>;
    Data data;
    Value() = default;
    Value(bool v):data(v){}
    Value(std::uint32_t v):data(v){}
    Value(std::int32_t v):data(v){}
    Value(double v):data(v){}
    Value(const char* v):data(std::string(v)){}
    Value(std::shared_ptr<Object> v):data(v){}
    bool IsObject() const {return std::holds_alternative<std::shared_ptr<Object>>(data);}
    bool IsDisplayObject() const;
    bool IsString() const {return std::holds_alternative<std::string>(data);}
    bool IsBoolean() const {return std::holds_alternative<bool>(data);}
    bool IsInt() const {return std::holds_alternative<std::int32_t>(data);}
    bool IsUInt() const {return std::holds_alternative<std::uint32_t>(data);}
    bool IsNumber() const {return std::holds_alternative<double>(data);}
    const char* GetString() const {return std::get<std::string>(data).c_str();}
    bool GetBoolean() const {return std::get<bool>(data);}
    auto GetInt() const {return std::get<std::int32_t>(data);}
    auto GetUInt() const {return std::get<std::uint32_t>(data);}
    auto GetNumber() const {return std::get<double>(data);}
    int GetType() const {return IsObject() ? 8 : 0;}
    bool GetMember(const char*, Value*) const;
    bool SetMember(const char*, const Value&);
    bool Invoke(const char*, Value*, const Value*, std::size_t);
    Object& obj() const {return *std::get<std::shared_ptr<Object>>(data);}
};
struct Object {
    bool display=false;
    bool refreshAllowed=true;
    bool writeAllowed=true;
    unsigned writes=0, refreshes=0;
    std::map<std::string,Value> members;
    std::vector<Value> buttons;
};
bool Value::IsDisplayObject() const {return IsObject()&&obj().display;}
bool Value::GetMember(const char* key, Value* out) const {
    if(!IsObject()) return false;
    const auto i=obj().members.find(key);
    if(i==obj().members.end()) return false;
    *out=i->second; return true;
}
bool Value::SetMember(const char* key,const Value& v) {
    if(!IsObject()||!obj().writeAllowed||!obj().members.contains(key)) return false;
    ++obj().writes;
    obj().members[key]=v;
    if(std::string(key)=="Visible"&&!v.GetBoolean()) obj().members["visible"]=false;
    return true;
}
bool Value::Invoke(const char* method,Value* out,const Value* args,std::size_t n) {
    if(!IsObject()) return false;
    if(std::string(method)=="RefreshButtons"&&n==0&&obj().refreshAllowed) {
        ++obj().refreshes; return true;
    }
    if(std::string(method)!="GetButtonByIndex"||n!=1||!args||!args[0].IsUInt()||!out) return false;
    const auto i=args[0].GetUInt();
    if(i>=obj().buttons.size()) return false;
    *out=obj().buttons[i]; return true;
}
Value Obj(bool display,std::initializer_list<std::pair<const std::string,Value>> fields={}) {
    auto p=std::make_shared<Object>();p->display=display;p->members=fields;return Value(p);
}
Value Button(const char* name, const char* label="TOGGLE CLOTHING") {
    return Obj(true,{{"name",name},{"label",label},{"Visible",true},{"Enabled",true},{"visible",true}});
}
Value Menu(std::vector<Value> buttons) {
    auto mgr=Obj(false,{{"NumButtons",static_cast<std::int32_t>(buttons.size())}});
    mgr.obj().buttons=std::move(buttons);
    return Obj(true,{{"ButtonBar_mc",Obj(true,{{"MyButtonManager",mgr}})}});
}
bool Bool(const Value& b,const char* k) {return b.obj().members.at(k).GetBoolean();}
using namespace BF::FooterCompatibility;
namespace RE { class TESObjectARMO { public: bool eligible = false; }; }
static bool MockClassifier(RE::TESObjectARMO* armor, bool) noexcept { return armor->eligible; }
static bool OtherClassifier(RE::TESObjectARMO*, bool) noexcept { return false; }
static void TestExtensionPolicy()
{
    using namespace BF::ClothingCompatibility;
    Registry registry;
    RE::TESObjectARMO body, modular;
    modular.eligible = true;
    auto stock = registry.Snapshot();
    assert(stock.MaxPieces()==4 && stock.Eligible(&body,true,false));
    assert(!stock.Eligible(&modular,false,false) && !stock.Eligible(nullptr,true,false));
    assert(!registry.Register(nullptr));
    assert(registry.Register(MockClassifier));
    assert(registry.Register(MockClassifier));
    assert(!registry.Register(OtherClassifier));
    auto extension = registry.Snapshot();
    assert(extension.MaxPieces()==16);
    assert(extension.Eligible(&modular,false,true));
    assert(extension.Eligible(&modular,false,false));
    assert(!extension.Eligible(&body,true,true)); // provider can exclude MOS skin pieces
    assert(stock.MaxPieces()==4 && stock.Eligible(&body,true,false));
}
int main() {
    TestExtensionPolicy();
    auto hab=Button("instance30","TOGGLE HAB SUIT");
    auto other=Button("otherButton","TOGGLE CLOTHING");
    auto vco=Button("vcoClothingButton","translated label");
    auto menu=Menu({hab,other,vco});
    auto bar=menu.obj().members.at("ButtonBar_mc");
    assert(BF::Preferences{}.hideVcoToggleClothing);
    assert(!BF::Preferences{}.nudeOnByDefault);
    assert(BF::HideVcoFromIni(L"1") && BF::HideVcoFromIni(L"") &&
           BF::HideVcoFromIni(L"invalid") && BF::HideVcoFromIni(L"2"));
    assert(!BF::HideVcoFromIni(L"0"));
    assert(Suppress(menu,true,false)==Result::DisabledByConfig);
    assert(Bool(vco,"Visible")&&Bool(vco,"Enabled")&&Bool(vco,"visible"));
    assert(vco.obj().writes==0&&bar.obj().refreshes==0);
    assert(Suppress(menu,false)==Result::NotPresent);
    assert(vco.obj().writes==0);
    assert(Suppress(menu,true)==Result::Suppressed);
    assert(!Bool(vco,"Visible")&&!Bool(vco,"Enabled")&&!Bool(vco,"visible"));
    assert(Bool(hab,"Visible")&&Bool(hab,"Enabled")&&Bool(other,"Visible")&&Bool(other,"Enabled"));
    assert(hab.obj().writes==0&&other.obj().writes==0&&bar.obj().refreshes==1);
    assert(Suppress(menu,true)==Result::AlreadyHidden&&vco.obj().writes==2&&bar.obj().refreshes==1);
    // Third-party tab re-entry re-enables the same object; reapply.
    vco.obj().members["Visible"]=true;vco.obj().members["Enabled"]=true;vco.obj().members["visible"]=true;
    assert(Suppress(menu,true,false)==Result::DisabledByConfig);
    assert(Bool(vco,"Visible")&&Bool(vco,"Enabled")&&bar.obj().refreshes==1);
    assert(Suppress(menu,true)==Result::Suppressed&&bar.obj().refreshes==2);
    // Fresh movie and new target object, no stored pointers.
    auto rebuilt=Button("vcoClothingButton");
    assert(Suppress(Menu({hab,rebuilt}),true)==Result::Suppressed);
    assert(!Bool(rebuilt,"Enabled"));
    assert(Suppress(Menu({hab,other}),true)==Result::NotPresent);
    auto dup1=Button("vcoClothingButton"),dup2=Button("vcoClothingButton");
    assert(Suppress(Menu({dup1,dup2}),true)==Result::Unsupported);
    assert(dup1.obj().writes==0&&dup2.obj().writes==0);
    auto bad=Button("vcoClothingButton");bad.obj().members.erase("Enabled");
    assert(Suppress(Menu({bad}),true)==Result::Unsupported&&bad.obj().writes==0);
    auto incomplete=Menu({hab,dup1});
    incomplete.obj().members.at("ButtonBar_mc").obj().members.at("MyButtonManager").obj().members["NumButtons"]=std::int32_t(3);
    assert(Suppress(incomplete,true)==Result::Unsupported&&dup1.obj().writes==0);
    auto blocked=Button("vcoClothingButton");blocked.obj().writeAllowed=false;
    assert(Suppress(Menu({blocked}),true)==Result::Failed&&Bool(blocked,"Enabled")&&Bool(blocked,"Visible"));
    auto refreshed=Menu({Button("vcoClothingButton")});
    refreshed.obj().members.at("ButtonBar_mc").obj().refreshAllowed=false;
    assert(Suppress(refreshed,true)==Result::Failed);
    // CharGenMenu startup requires the three actual preset callback fields.
    auto cgm=Obj(true,{{"PresetPage_mc",Obj(true)},{"GetDocumentsDirectory",Obj(false)},{"GetExecutableDirectory",Obj(false)}});
    assert(!WaitForPresetCallbacks(cgm,false)); // no SFEE requirement
    assert(WaitForPresetCallbacks(cgm,true));
    cgm.obj().members["GetDirectoryListing"]=Obj(false);
    assert(!WaitForPresetCallbacks(cgm,true));
    assert(!WaitForPresetCallbacks(Menu({hab}),true));
    cgm.obj().members["GetDirectoryListing"]=Value{};
    assert(WaitForPresetCallbacks(cgm,true));
    std::cout<<"PASS: preference defaults/opt-out, stable clothing API, exact VCO identity, missing/duplicate/invalid targets, native button preservation, repeated/rebuilt target, failures, SFEE readiness.\n";
}
