// html2pdf 的大文件版：等页面里所有图片加载完再打印，等 PDF 文件写完（大小稳定）再退出。
import AppKit
import WebKit
let args = CommandLine.arguments
let input = URL(fileURLWithPath: args[1]), output = URL(fileURLWithPath: args[2])
func size() -> Int { (try? FileManager.default.attributesOfItem(atPath: output.path)[.size] as? Int) ?? -1 }
class D: NSObject, WKNavigationDelegate {
  func waitImages(_ w: WKWebView, _ tries: Int) {
    w.evaluateJavaScript("Array.from(document.images).every(i=>i.complete)") { r, _ in
      if (r as? Bool) == true || tries > 600 { self.printIt(w) }
      else { DispatchQueue.main.asyncAfter(deadline: .now() + 1) { self.waitImages(w, tries + 1) } }
    }
  }
  func webView(_ w: WKWebView, didFinish n: WKNavigation!) {
    DispatchQueue.main.asyncAfter(deadline: .now() + 2) { self.waitImages(w, 0) }
  }
  func printIt(_ w: WKWebView) {
    try? FileManager.default.removeItem(at: output)
    let pi = NSPrintInfo()
    pi.paperSize = NSSize(width: 595.2756, height: 841.8898)
    pi.topMargin = 0; pi.bottomMargin = 0; pi.leftMargin = 0; pi.rightMargin = 0
    pi.horizontalPagination = .fit; pi.verticalPagination = .automatic
    pi.isHorizontallyCentered = false; pi.isVerticallyCentered = false
    pi.jobDisposition = .save
    pi.dictionary()[NSPrintInfo.AttributeKey.jobSavingURL] = output
    let op = w.printOperation(with: pi)
    op.showsPrintPanel = false; op.showsProgressPanel = false
    op.view?.frame = NSRect(x: 0, y: 0, width: 595.2756, height: 841.8898)
    op.runModal(for: NSWindow(), delegate: nil, didRun: nil, contextInfo: nil)
    var last = -1, same = 0, t = 0
    Timer.scheduledTimer(withTimeInterval: 1, repeats: true) { _ in
      let s = size(); t += 1
      if s > 0 && s == last { same += 1 } else { same = 0 }
      last = s
      if same >= 5 || t > 1200 { exit(s > 0 ? 0 : 1) }
    }
  }
}
let app = NSApplication.shared
let d = D()
let wv = WKWebView(frame: NSRect(x: 0, y: 0, width: 794, height: 1123), configuration: WKWebViewConfiguration())
wv.navigationDelegate = d
wv.loadFileURL(input, allowingReadAccessTo: input.deletingLastPathComponent())
app.run()
