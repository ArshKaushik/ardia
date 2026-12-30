#include "third_party/blink/renderer/core/inspector/main_thread_debugger.h"
#include "third_party/blink/renderer/core/loader/document_loader.h"
#include "third_party/blink/renderer/core/loader/frame_loader.h"
#include "third_party/blink/renderer/core/loader/progress_tracker.h"
#include "third_party/blink/renderer/core/probe/core_probes.h"
#include "third_party/blink/renderer/core/script/classic_script.h"
#include "frame_stand_ins.h"

namespace blink {

void ScriptController::DiscardFrame() {
  LocalFrame* frame = window_->GetFrame();
  DCHECK(frame);
  auto* previous_document_loader = frame->Loader().GetDocumentLoader();
  DCHECK(previous_document_loader);
  auto params =
      previous_document_loader->CreateWebNavigationParamsToCloneDocument();
  WebNavigationParams::FillStaticResponse(params.get(), "text/html", "UTF-8",
                                          base::span<const char>());
  params->frame_load_type = WebFrameLoadType::kReplaceCurrentItem;
  frame->Loader().CommitNavigation(std::move(params), nullptr,
                                   CommitReason::kDiscard);
  MemoryCache::Get()->EvictResources();
}

}
