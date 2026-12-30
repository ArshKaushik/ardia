#ifndef DISCARDED_PAGE_FRAME_STAND_INS_H_
#define DISCARDED_PAGE_FRAME_STAND_INS_H_

#include <functional>
#include <span>

#include "third_party/blink/renderer/core/loader/history_item.h"

namespace base {
using std::span;
}

namespace blink {

enum class CommitReason { kDiscard };
enum class WebFrameLoadType { kStandard, kReplaceCurrentItem };

struct WebNavigationParams {
  static void FillStaticResponse(WebNavigationParams*, const char*, const char*, base::span<const char>) {}
  WebFrameLoadType frame_load_type = WebFrameLoadType::kStandard;
};

struct DocumentLoader {
  std::unique_ptr<WebNavigationParams> CreateWebNavigationParamsToCloneDocument() {
    return std::make_unique<WebNavigationParams>();
  }
  HistoryItem* GetHistoryItem() const { return history_item; }
  HistoryItem* history_item = nullptr;
};

struct FrameLoader {
  DocumentLoader* GetDocumentLoader() { return document_loader; }
  void CommitNavigation(std::unique_ptr<WebNavigationParams>, std::nullptr_t, CommitReason) {
    page_hides();
    page.Clear();
    document_loader = &empty_loader;
  }
  Member<Document> page;
  std::function<void()> page_hides = [] {};
  DocumentLoader* document_loader = nullptr;
  DocumentLoader empty_loader;
};

struct LocalFrame {
  FrameLoader& Loader() { return loader; }
  FrameLoader loader;
};

struct LocalDOMWindow {
  LocalFrame* GetFrame() { return frame; }
  LocalFrame* frame;
};

struct MemoryCache {
  static MemoryCache* Get() {
    static MemoryCache cache;
    return &cache;
  }
  void EvictResources() {}
};

struct ScriptController {
  void DiscardFrame();
  LocalDOMWindow* window_;
};

}

#endif
