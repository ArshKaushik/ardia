#ifndef HISTORY_ITEM_H_
#define HISTORY_ITEM_H_

#include "stand_ins.h"

namespace blink {

class HistoryItem {
 public:
  Vector<String> GetReferencedFilePaths() const;
  const Vector<String>& GetDocumentState() const;
  void SetDocumentState(const Vector<String>&);
  void SetDocumentState(DocumentState*);
  void ClearDocumentState();

  void SetURL(const KURL&);
  void SetURLString(const String&);
  void SetStateObject(scoped_refptr<SerializedScriptValue>);

 private:
  mutable Vector<String> document_state_vector_;
  Member<DocumentState> document_state_;
  scoped_refptr<SerializedScriptValue> state_object_;
};

}

#endif
