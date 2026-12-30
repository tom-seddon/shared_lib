// (shared_lib doesn't depend on json.hpp, but its warning settings (in
// shared_common.cmake) are probably the cause of this.)

// See https://github.com/cspiegel/garglk/commit/1734a95cca91d923dc3cc254b12944805c57f7df

// See https://github.com/nlohmann/json/issues/3808
//
// See https://github.com/nlohmann/json/issues/4657
//
// See https://github.com/nlohmann/json/pull/4704 (maintainers won't
// fix it)

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
#elif defined _MSC_VER
#pragma warning(push)
#pragma warning(disable : 5262) //implicit fall-through occurs here; are you missing a break statement? Use [[fallthrough]] when a break statement is intentionally omitted between cases
#endif
