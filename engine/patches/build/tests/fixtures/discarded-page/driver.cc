#include <cstdio>

#include "frame_stand_ins.h"

using namespace blink;

namespace {

void Sleep(const char* name, bool has_form, bool has_history) {
  HistoryItem item;
  LocalFrame frame;
  auto* page = new Document;
  frame.loader.page = page;
  if (has_form) {
    page->fields = {"typed"};
    item.SetDocumentState(new DocumentState(*page));
    frame.loader.page_hides = [page] { page->fields.push_back("written on pagehide"); };
  } else {
    item.SetDocumentState(Vector<String>{"restored"});
  }
  DocumentLoader loader;
  loader.history_item = has_history ? &item : nullptr;
  frame.loader.document_loader = &loader;
  LocalDOMWindow window{&frame};
  ScriptController{&window}.DiscardFrame();
  std::printf("%s alive=%d", name, Document::alive);
  for (const String& field : item.GetDocumentState()) std::printf(" [%s]", field.c_str());
  std::printf("\n");
}

}

int main() {
  Sleep("form", true, true);
  Sleep("restored-only", false, true);
  Sleep("no-history", false, false);
}
