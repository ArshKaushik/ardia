#ifndef DISCARDED_PAGE_STAND_INS_H_
#define DISCARDED_PAGE_STAND_INS_H_

#include <cassert>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#define DCHECK(condition) assert(condition)

namespace blink {

using String = std::string;
template <typename T>
using Vector = std::vector<T>;
template <typename T>
using scoped_refptr = std::shared_ptr<T>;
struct SerializedScriptValue {};
struct KURL {};
struct FormController {
  static Vector<String> GetReferencedFilePaths(const Vector<String>&) { return {}; }
};

template <typename T>
class Member {
 public:
  Member() = default;
  Member(const Member&) = delete;
  ~Member() { Clear(); }
  Member& operator=(T* object) {
    if (object) object->holders++;
    Clear();
    object_ = object;
    return *this;
  }
  void Clear() {
    if (T* object = std::exchange(object_, nullptr); object && !--object->holders) delete object;
  }
  T* operator->() const { return object_; }
  explicit operator bool() const { return object_; }

 private:
  T* object_ = nullptr;
};

struct Document {
  static inline int alive = 0;
  Document() { ++alive; }
  ~Document() { --alive; }
  int holders = 0;
  Vector<String> fields;
};

struct DocumentState {
  explicit DocumentState(Document& page) { document = &page; }
  Vector<String> ToStateVector() const { return document->fields; }
  int holders = 0;
  Member<Document> document;
};

}

#endif
