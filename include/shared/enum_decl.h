#include "enums.h"

#if EINTERNAL
#define EPREFIX static
#else
#define EPREFIX
#endif

#ifdef _MSC_VER

#define EEND__EXTRA()
#define EEND__USED_RETAIN()

#else

#define EEND__EXTRA()
#define EEND__USED_RETAIN() __attribute__((used, retain))

#endif

// The ENAME##BaseType thing is a bit ugly, but at this point the actual type
// isn't available. And when an ordinary enum, it can't be forward declared.
#define EBEGIN__BODY(COLON_BASE_TYPE, BASE_TYPE)                               \
    typedef BASE_TYPE CONCAT2(ENAME, BaseType);                                \
    EPREFIX const char *UNUSED CONCAT3(Get, ENAME, EnumName)(BASE_TYPE value); \
    enum ENAME COLON_BASE_TYPE {

#define EBEGIN() EBEGIN__BODY(, int)
#define EBEGIN_DERIVED(BASE_NAME) EBEGIN__BODY( : BASE_NAME, BASE_NAME)

#define EN(NAME) NAME,
#define ENV(NAME, VALUE) NAME = (VALUE),
#define EPN(NAME) EN(CONCAT3(ENAME, _, NAME))
#define EPNV(NAME, VALUE) ENV(CONCAT3(ENAME, _, NAME), VALUE)

#define EPN_BIT_FLAG(NAME, BIT) \
    EQPNV(NAME, 1 << (BIT))     \
    EPN_BIT_FIELD(NAME, (BIT), 1)

#define EPN_BIT_FIELD(NAME, BIT, WIDTH)                      \
    EQPNV(CONCAT2(NAME, Shift), (BIT))                       \
    EQPNV(CONCAT2(NAME, Mask), ((uint64_t)1 << (WIDTH)) - 1) \
    EQPNV(CONCAT2(NAME, Width), (WIDTH))

#define EPN_BIT_FIELD_ENUM(NAME, BIT, WIDTH, ENAME2) EPN_BIT_FIELD(NAME, (BIT), (WIDTH))

#define EQN(NAME) EN(NAME)
#define EQNV(NAME, VALUE) ENV(NAME, VALUE)
#define EQPN(NAME) EPN(NAME)
#define EQPNV(NAME, VALUE) EPNV(NAME, VALUE)

// Supply UI name for the previously defined value.
#define EUI_NAME(...)

// Exclude previously defined value from serializable hash.
#define EEXCLUDE_FROM_SERIALIZABLE_HASH()

// Set traits field NAME to VALUE.
//
// This is designed for use with the hack-/bodge-type flags (e.g., wip,
// may_deserialize_numbers).
#define EMETA_TRAITS_FIELD(NAME, VALUE)

// Specify that this enum is N bits wide, rather than whatever size it actually
// is.
#define EMETA_SIZE_BITS(N)

#define EEND__BODY(SERIALIZABLE_HASH, IS_SERIALIZABLE_CONSTEXPR)                      \
    }                                                                                 \
    ;                                                                                 \
                                                                                      \
    template <>                                                                       \
    struct EnumTraits<ENAME> : public EnumTraitsBaseTyped<CONCAT2(ENAME, BaseType)> { \
        typedef CONCAT2(ENAME, BaseType) BaseType;                                    \
        typedef ENAME EnumType;                                                       \
        typedef const char *(*GetNameFn)(BaseType);                                   \
        static const GetNameFn GET_NAME_FN;                                           \
        static constexpr bool IS_SERIALIZABLE = (IS_SERIALIZABLE_CONSTEXPR);          \
        EnumTraits();                                                                 \
                                                                                      \
        static const EnumTraits<ENAME> s_traits;                                      \
    };                                                                                \
                                                                                      \
    EEND__USED_RETAIN()                                                               \
    inline const EnumTraits<ENAME> EnumTraits<ENAME>::s_traits;                       \
                                                                                      \
    template <>                                                                       \
    inline const EnumTraitsBase *GetEnumTraitsForType<ENAME>() {                      \
        return &EnumTraits<ENAME>::s_traits;                                          \
    }

EEND__EXTRA()

#define EEND_SERIALIZABLE(HASH) EEND__BODY(HASH, true)
#define EEND() EEND__BODY(nullptr, false)

//#define EOVERLOAD() const char *GetEnumValueName(ENAME value);

#define NBEGIN_DERIVED(TYPE)                                              \
    EPREFIX const char *UNUSED CONCAT3(Get, ENAME, EnumName)(TYPE value); \
    EPREFIX const EnumTraitsBase *CONCAT3(Get, ENAME, EnumTraits)();      \
                                                                          \
    template <>                                                           \
    inline const EnumTraitsBase *GetEnumTraitsForType<ENAME>() {          \
        return CONCAT3(Get, ENAME, EnumTraits)();                         \
    }

#define NBEGIN() NBEGIN_DERIVED(ENAME)
#define NEND()
#define NN(NAME)
//#define NOVERLOAD() const char *GetEnumValueName(ENAME value);
