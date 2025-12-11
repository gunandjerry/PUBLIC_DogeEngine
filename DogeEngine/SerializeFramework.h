#pragma once

// 직렬화 형식
#include "cereal/archives/binary.hpp"


// 직렬화 가능한 구조
#include "cereal/types/array.hpp"
#include "cereal/types/atomic.hpp"
#include "cereal/types/chrono.hpp"
#include "cereal/types/deque.hpp"
#include "cereal/types/functional.hpp"
#include "cereal/types/list.hpp"
#include "cereal/types/map.hpp"
#include "cereal/types/stack.hpp"
#include "cereal/types/set.hpp"
#include "cereal/types/string.hpp"
#include "cereal/types/unordered_map.hpp"
#include "cereal/types/unordered_set.hpp"
#include "cereal/types/vector.hpp"


// 지원하는 타입으로 이루어진 레코드의 직렬화
#define DOGE_SERIALIZE_RECORD(...) \
template <class Archive> \
void serialize(Archive& archive) \
{ \
    archive(__VA_ARGS__); \
}

// 지원하는 타입 + SERIALIZE_RECORD가 정의된 타입으로 이루어진 구조체의 직렬화
#define DOGE_SERIALIZE_SAVE(...) \
template <class Archive> \
void save(Archive& archive) const \
{ \
    archive(data); \
}

// 지원하는 타입 + SERIALIZE_RECORD가 정의된 타입으로 이루어진 구조체의 역직렬화
#define DOGE_SERIALIZE_LOAD(...) \
template <class Archive> \
void load(Archive& archive) const \
{ \
    archive(data); \
}