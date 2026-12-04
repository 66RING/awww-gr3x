import AppKit
import WebKit
let args = CommandLine.arguments
let input = URL(fileURLWithPath: args[1]), output = URL(fileURLWithPath: args[2])
class D: NSObject, WKNavigationDelegate {
  var wv: WKWebView!
  func webView(_ w: WKWebView, didFinish n: WKNavigation!) {
    DispatchQueue.main.asyncAfter(deadline: .now() + 1.5) {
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
      DispatchQueue.main.asyncAfter(deadline: .now() + 3) { exit(0) }
    }
  }
}
let app = NSApplication.shared
let d = D()
let cfg = WKWebViewConfiguration()
let wv = WKWebView(frame: NSRect(x: 0, y: 0, width: 794, height: 1123), configuration: cfg)
d.wv = wv
wv.navigationDelegate = d
wv.loadFileURL(input, allowingReadAccessTo: input.deletingLastPathComponent())
app.run()
