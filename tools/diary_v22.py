# -*- coding: utf-8 -*-
"""AWWW 开发日记 · 详细版（从初代 GR 写起，标出可做视频的爆点 / 爽点）。
只输出到 work/v22/diary_long，不碰已交付的 deliverables 和桌面文件夹。
排版组件沿用 manual21.py（只 import，不改它）。"""
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import manual21 as M21
from manual21 import Doc, esc, LAB

OUT = LAB / 'work/v22/diary_long'
A = OUT / 'assets'

CSS_EXTRA = r"""
.ent{display:grid;grid-template-columns:24mm 1fr;gap:5mm;padding:4.2mm 0 3.6mm;border-bottom:.5pt solid #e5e5ea}
.ent .d{font-size:16pt;font-weight:600;letter-spacing:-.3pt;line-height:1}
.ent .w{font-size:7.4pt;color:#a8823f;font-weight:600;letter-spacing:.8pt;margin-top:1.6mm;line-height:1.4}
.ent h3{margin:0 0 1.2mm;font-size:11pt}
.ent p{font-size:9pt;line-height:1.68;margin:0 0 1.6mm}
.q{font-size:9pt;line-height:1.6;color:#1d1d1f;border-left:.8mm solid #d2d2d7;padding:.4mm 0 .4mm 3mm;margin:1.6mm 0 2mm}
.q b{color:#86868b;font-weight:500;font-size:7.6pt;margin-left:1.5mm}
.num{font-family:"SF Mono",Menlo,monospace;font-size:8.4pt;background:#f5f5f7;border-radius:1.6mm;padding:2mm 3mm;margin:1.6mm 0 2mm;line-height:1.7;color:#424245}
.bp{border-radius:2mm;padding:2.4mm 3.4mm;margin:2mm 0 1mm;font-size:8.6pt;line-height:1.6}
.bp .k{display:inline-block;font-size:7.2pt;font-weight:700;letter-spacing:1pt;border-radius:1.2mm;padding:.2mm 1.6mm;margin-right:2mm;color:#fff}
.bp .s{display:block;color:#6e6e73;font-size:7.9pt;margin-top:.8mm}
.boom{background:#fdf1ee}.boom .k{background:#c2472f}
.joy{background:#eef6ef}.joy .k{background:#3d8a4f}
.chap{font-size:9pt;color:#6e6e73;line-height:1.7}
.bt td{font-size:8.5pt}.bt td:first-child{white-space:nowrap;font-weight:600}
.pill{display:inline-block;font-size:7pt;font-weight:700;color:#fff;border-radius:1.2mm;padding:.1mm 1.4mm}
.pb{background:#c2472f}.pj{background:#3d8a4f}
"""

# ---------------------------------------------------------------- 内容
# 每条：日期, 小标签, 标题, 版本标签, 正文段落[], 原话[(话, 出处)], 数字块(可空), 点[(类型 boom/joy, 一句话, 镜头建议)]
GR1 = [
    ('10.11', 'GR1 · 起点', '一台 2013 年的 GR，一个念头', ['原厂 5.01'],
     ['手里是 2013 年的初代理光 GR（APS-C）。机主当时还在 2.03，先把固件升到最后一版 5.01，然后把 5.01 的官方固件包拆开研究。',
      '第一天就定下边界：只改外观，不改原厂功能；版本号、机型检查一个都不伪造；每个包都带一份逐字节原样保留的原厂 5.01 备份，随时能刷回去。'],
     [], '',
     [('joy', '一台十三年前的老相机，被重新「打开」：开场就是拆固件包。', '镜头：老 GR 放桌上 → 电脑上展开固件文件夹。')]),
    ('10.14', 'GR1 · V1', '第一个包：九宫格菜单', ['V1'],
     ['V1 是一个真的 .frm 固件文件，不是网页模拟。内容只有一件事：把原厂菜单换成九宫格首页，20 个拍摄项可以长按编辑，布局存在 SD 卡上。',
      '随包写了 11 步的「真机测试顺序」：从「能不能识别更新文件」开始，一层一层往下验，出问题立刻停。两个目录里的文件同名不同内容，说明里反复强调「别混在同一张卡上」。'],
     [], '',
     [('joy', '第一次在 2013 年的屏幕上看到自己画的九宫格。', '素材：V1 真机菜单照片 / 录屏。')]),
    ('10.15', 'GR1 · 一天四版', '水波纹背景和一条诊断条码', ['V2', 'V3', 'V4', 'V5'],
     ['V2 修进入子菜单时九宫格残留在背景上；V3 修长按编辑后焦点卡住、「取消」选不中。',
      'V4 想要漂亮：水波纹背景、黑色照片边框、淡淡的爱物为玩标记，图片放在 SD 卡的 GRSTYLE.BIN 里。程序放进固件的扩展区，9548 字节只剩 383 字节。结果真机一开菜单——还是原厂菜单。',
      '看不到日志怎么办？V5 在菜单最下方 432–458 行画了四行黑白条码，把「卡在哪一步、错误码、内存申请结果」直接画到屏幕上。机主拍回一张照片 IMG_3523：第 1 行读出 8（资源会话失败），第 4 行读出 2（原厂内存申请失败）。原因找到了——一口气要 894,176 字节内存，相机不给。'],
     [], '扩展区 9165 / 9548 字节，剩 383\n内存申请 894,176 字节 → 失败（状态 2）',
     [('boom', '相机不会说话，就让它在屏幕上「打条码」：一张照片破案。', '镜头：IMG_3523 底部条码放大 → 逐行翻译成文字。'),
      ('joy', '用手机拍屏幕当调试器，比任何日志都直接。', '')]),
    ('10.15', 'GR1 · V6 / V7', '花屏，按键全死', ['V6', 'V7'],
     ['V6 把背景改成逐行 LZ 压缩、图标透明度改成游程压缩，直接在压缩数据上画，内存申请降到 213,156 字节（少了约 76%）。电脑里 40 项检查全过。',
      '真机上：花屏，按键无响应。机主把 SD 卡拔掉再开机，相机恢复正常。V6 立刻停用。',
      'V7 换思路：不从卡上读图了，灰色深渐变背景直接画在固件里，不需要 GRSTYLE.BIN。'],
     [], '894,176 → 213,156 字节（-76%）',
     [('boom', '电脑里全对，真机花屏——第一次见识「模拟通过 ≠ 真机能用」。', '镜头：花屏画面 → 拔卡 → 开机恢复。')]),
    ('10.16', 'GR1 · V8', '编辑能存住了', ['V8'],
     ['修了「再次长按撤销版面」的错误：编辑页再长按，弹出「完成」，确认后才保存，保存成功才退出。菜单这条线到 V8 告一段落。'],
     [], '', []),
    ('10.22', 'GR1 · V9–V12', '2.35:1 宽银幕', ['V9', 'V10', 'V11', 'V12'],
     ['在机主自己的第三方 LUT + 负片底版上，加宽银幕画幅：JPG 输出 4928×2096（2.35:1），RAW 照样保留 3:2。',
      'V10 修回放；V11 给取景遮幅补了 28 字节；V12 修掉取景画面被拉伸。V12 在真机上跑通，之后所有 GR1 版本都从它出发。'],
     [], '4928 × 2096 = 2.35 : 1',
     [('joy', '一台 GR 拍出电影宽银幕：取景框上下黑边一出来就有感觉。', '镜头：同一场景 3:2 与 2.35:1 对比。')]),
    ('11.20', 'GR1 · 两天十版', '胶片工作台', ['V13–V22'],
     ['隔了一个月重新开工。V13 按 OK 从卡上读文件、打开胶片选择页；V14–V16 一直在追一个怪问题：胶片页底部的说明文字不出来，要整窗口刷新一次才显示。',
      'V17 做成独立的胶片工作台；V18 页面卡在取景画面上面关不掉；V19 做出「3D 胶卷陈列室」；V20 EFFECT 键直达胶片库；V21 更顺滑；V22 改成两页。'],
     [], '',
     [('joy', '「3D 胶卷陈列室」：一排胶卷在相机屏幕里转——后来 IIIx 上机主还专门要它回来。', '素材：V19 页面录屏。')]),
    ('11.22', 'GR1 · 改名 AWWW', '一天十六版', ['V23–V38'],
     ['正式改名 AWWW。V26–V27 又用了大号数字诊断图；V29 刷完提示「应用失败」；V30–V32 做质感样张页（咖啡馆、夜晚车站灯箱……）；V33 13 套配方重新调色，并逐一检查 4096 色调色板；V34 半按快门试色；V35 正式版；V36 30 卷胶片桶、55 页界面。',
      'V37：刷完显示「更新完成」，开机黑屏，镜头伸出又缩回，拔卡也起不来。机主拿出装着原厂 5.01 的备用卡，关机按住「上方向＋播放」进入升级界面刷回去。V38 修启动问题。'],
     [('恢复了，现在正常了', '机主 · V37 刷回原厂后')], '',
     [('boom', 'V37 黑屏：镜头伸缩、屏幕不亮，靠「上＋播放」组合键救回来。', '镜头：黑屏 + 镜头伸缩 → 换卡 → 组合键 → 升级界面出现。'),
      ('joy', '「恢复了，现在正常了」——一句话的松一口气。', '')]),
    ('11.23', 'GR1 · V39–V43', '色彩测试打成十个小包', ['V39–V43'],
     ['V40 刚出就撤回；V42 又一次开机黑屏、按快门后黑屏且没存下 JPG，停用并刷回 5.01。',
      'V43 把色彩测试拆成 A 到 J 一组小包，一次只验一件事。V43 是在 GR1 上正常工作的最后一版。'],
     [], '', []),
    ('11.24', 'GR1 · V44–V47', '变砖', ['V44', 'V45', 'V46', 'V47'],
     ['V44–V46 做胶片桶图标。V47 加新画幅：刷完显示「更新完成」，开机黑屏、电源灯常亮，换卡后连升级界面也进不去了。之前两次救命的「上＋播放」这次没用。',
      '复盘：V47 改到的那段程序里正好有原厂的升级确认画面，SD 卡这条退路跟着一起断了。更根本的是，没在实体相机上验证过的东西被当成了能刷的包。'],
     [], '',
     [('boom', '全片最大的反转：救过两次命的组合键，第三次不灵了。', '镜头：电源灯常亮的特写，几秒静默。'),
      ('boom', '变砖换来的规矩：「未放行_勿刷」、不碰开机和升级、每版先在电脑里把整台相机跑一遍。', '可以做成转场：GR1 黑屏 → 切到 IIIx 的仿真画面。')]),
    ('11.26', 'GR1 · V48 / V49', '回到 V12 重来', ['V48', 'V49'],
     ['回到真机跑通过的 V12 底版重新做：V48、V49 加上 46 卷导入列表和质感（颗粒、柔光、画幅、时间戳）。GR1 这台的后续是另一条故事线，这本日记不展开。'],
     [], '', []),
]

IIIX = [
    ('11.24', 'IIIx · 第 1 天', '先读懂这台相机，一个字节都不写', ['可行性'],
     ['换到 GR IIIx（原厂 1.60）。第一天只读不写：核对固件包，发现 IIIx 1.60 的系统和 GR III 2.10 是同一份代码；读出菜单图片格式；找到出片调色的位置；搭起第一版仿真，在电脑里单独调用相机自己的函数，跑了 6 轮。'],
     [], '',
     [('joy', '「IIIx 1.60 = GR III 2.10」：一台相机的固件里藏着另一台相机。', '')]),
    ('11.25', 'IIIx · 第 2 天', '在电脑里把相机开起来', ['冷启动仿真', '备份研究'],
     ['最硬的一天。多核、中断、I2C、eMMC、副 CPU 握手、SD 卡槽，一个个外设写模型，直到电脑里能把相机从上电跑到系统启动、走进升级程序。原厂和改装版各跑 6000 万步，逐块比对。',
      '同时研究备份：真正怕丢的不是固件，而是每台相机出厂时各自的校准数据（E: 盘）。'],
     [], '冷启动对比：6000 万步',
     [('boom', '为了不再变砖，先在电脑里造一台「虚拟 GR IIIx」。', '镜头：终端里滚动的步数 → 两条曲线完全重合。')]),
    ('11.26', 'IIIx · 第 3 天', '第一次上机，第一卷 Portra', ['备份', 'V1', 'V2', 'V3', 'V4D', 'V5D'],
     ['先备份：183 个文件，存两份。然后先刷回原厂走一遍，彩排「出事了怎么回来」。',
      'V1 是一张测试卡「AWWW 上机测试 1」，只验证屏幕的 RGB 顺序对不对——对了。V2 只做一卷 Portra 400：R0003818 和 R0003819 两张对比，饱和度读数 69 对 56，色彩真的变了。',
      'V3 把入口改到 OK 键；V4D、V5D 是两个诊断版，专门追 DISP 键漏给原厂、开机按 OK 闪一下的问题。'],
     [], '备份 183 个文件 × 2\nR0003818 / R0003819：饱和度 69 / 56',
     [('joy', '第一张「自己的」Portra 400 从 GR IIIx 里出来。', '镜头：两张原图左右并排，拖动分割线。'),
      ('joy', '刷之前先演练刷回去：有退路才敢往前走。', '')]),
    ('11.27', 'IIIx · 第 4 天', '完整菜单上线', ['V7', 'V8'],
     ['V7 一次做完完整胶片菜单：从卡上读整页图、←→ 换卷、ADJ 切页、收藏、取景小图标、质感页、关于页。机主真机反馈一串（比如质感没生效），V8 逐条修，质感四项（颗粒、柔光、时间戳、画幅）全部做完。'],
     [], '', []),
    ('11.28', 'IIIx · 第 5 天', '「闪了 5、6 次」', ['V9', 'V10'],
     ['V9 打磨界面，800T、400D 做出灯周围的红色光晕；机主点名要把 GR1 时代的「裸眼 3D」胶卷找回来。V10 让页面开机自动拷进相机，用了 1.4 秒，从此换卡、格式化卡都不怕。',
      '但开机按第一下 OK，菜单会闪。V10 的测试单上专门写了一步：「数一下闪了几次」。机主数出来：5、6 次。'],
     [('闪了 5、6 次', '机主 · V10 开机按 OK')], '页面自动拷进机内：1.4 秒',
     [('boom', '让机主「数闪了几次」——把一个难描述的 bug 变成一个数字。', '镜头：慢放菜单闪烁，屏幕角落计数 1、2、3……')]),
    ('11.29', 'IIIx · 第 6 天', '「一下都不闪了，完美」', ['V11', 'V11b', 'V11c', 'V12'],
     ['V11 上线一卷 36 张和片边读数，时间戳照着参考图一像素一像素复刻。机主上机：开机、打开都很快、不闪，回显遮幅「很完美，就要这种效果」。',
      'V11b 修录像状态；V11c 修叶子视图重画导致的闪烁。机主刷完：「一下都不闪了，完美」。闪烁问题正式关闭。',
      '晚上 V12 大版本：录像也有胶片色和画幅、自己的关机画面、回放显示胶片图标、片边曝光读数，菜单改成六个标签。机主真机列回来 12 条问题。'],
     [('很完美，就要这种效果', '机主 · V11 回显遮幅'), ('一下都不闪了，完美', '机主 · V11c')], '',
     [('joy', '从「闪了 5、6 次」到「一下都不闪了，完美」：一天之内的逆转。', '镜头：前后两段同样操作的录屏对剪。'),
      ('joy', '一卷 36 张：拍一张过一张，拍满才能回看——把数码相机变慢。', '镜头：片边计数 35 → 36 → 回放解锁。')]),
    ('11.30', 'IIIx · 第 7 天', '快门拦不住', ['V13', 'V14', 'V15', 'V16', 'V17'],
     ['一卷 36 张的规矩是：没过片不能拍、没拍满不能回看。V13 真机：照样能回看、待过片照样能拍。原因是按键函数有三个调用处，V13 只换了一处，仿真也只从这一处进——所以仿真过了，真机没拦住。',
      'V14 改挂函数入口：回放拦住了，快门还是拦不住，连拍满了也能拍。推断：拍照根本不靠 APP 收到的「全按」消息启动，更底层有别人接走了。',
      'V15 下到快门底层判断。真机：待过片还能拍，而且开机重启后相机自己拍了一张，有快门声。查下去是原厂把我们改出来的状态跳变当成了「按下」，假按了一次快门。',
      'V16 挂到 S1/S2 开关的 GetMessage，终于拦住。V17 读卡发现今天拍的照片里都没有 AWWW 标记：284 张的 makernote 第 26–27 字节都是 3F 0F——原厂自己在那里写了东西，我们不该整段覆盖。'],
     [('开机重启后自动拍一张（有快门声）', '机主 · V15')], 'V13 → V14 → V15 → V16：同一个问题挂了四个位置\n284 张 makernote：第 26–27 字节 = 3F 0F',
     [('boom', '「开机自己拍了一张」：相机像是有了自己的想法。', '镜头：开机 → 咔嚓一声 → 机主愣住。'),
      ('boom', '一天五版，四次换挂点，一层一层往下挖到快门的最底层。', '可以做成「剥洋葱」示意图：APP → 函数入口 → 快门判断 → S1/S2 开关。')]),
    ('11.30', 'IIIx · V18', '作废整卷、Fn 指引', ['V18'],
     ['作废整卷真的删除照片；加了 Fn 指引；片边加电池 / 白平衡 / 裁切 / 微距；曝光补偿刻度尺；查清 exFAT 卡上关机图读不到的原因。'],
     [], '', []),
    ('12.01', 'IIIx · 第 8 天', '过热：画面一样，算得少一半', ['V19', 'V20'],
     ['V19 只做外观：新时间戳、第一个标签改叫「相机」、各页加爱物为玩徽章，还在固件里留了一段话给拆包的人。全套验证通过，放行拷卡。',
      '下午真机连拍到第 12 张左右提示过热。关掉时间戳就能拍满 36 张。一量：新时间戳每张要多算约 4 亿条指令（日期时间一项 4.85 亿）。',
      'V20 只省计算量：照片逐字节、屏幕逐像素和 V19 对比，156 组全部相同。机主常用设置（颗粒弱 + 日期时间 + 2.35）从每张 6.01 亿条降到 2.72 亿条。从此每版放行前都要量计算量。'],
     [], '日期时间戳   485.1M → 162.5M\n颗粒         275.9M → 180.6M\n画幅 2.35    22.7M → 3.6M\n机主常用设置 601.0M → 272.0M\n逐字节对比   156 组，不同 0 组',
     [('boom', '外观全验证过了，相机却热了：没人测过「算得多不多」。', '镜头：过热提示 → 计数器停在 12。'),
      ('joy', '画面一个像素不变，计算量砍掉一半多：601M → 272M。', '镜头：两组数字条形对比，一格一格缩短。')]),
    ('12.01', 'IIIx · V21', '拦错了视图', ['V21'],
     ['傍晚机主录了一段视频：上着卷开机，还会闪出原厂的 Fn 快捷说明框。V18 明明拦过它——回去一查，V18 拦的是另一个视图（取景操作指引），真正的 Fn 框是一个列表视图，第 45 号。',
      'V21 改拦这个列表的「显示开关」：装着卷时永远传「不显示」，没装卷时原样放行。机主刷完：「刷好了，Fn 框不出来了」。'],
     [('刷好了，Fn 框不出来了', '机主 · V21')], '',
     [('joy', '一段十几秒的手机视频，定位到固件里第 45 号视图。', '镜头：机主视频逐帧 → 圈出 Fn 框 → V21 前后对比。')]),
    ('12.01', 'IIIx · V22', '差的那一点亮度', ['V22'],
     ['晚上机主补报一件当时忘了说的事：800T 的说明写着「亮灯周围有红色光晕」，可曝光补偿拉到 +3、灯已经严重过曝，照片上还是一点红都没有。',
      '一开始以为只是红晕太弱，画了加强方案的示意图。机主回：曝光补偿拉到 +3、灯严重过曝也看不到。回去顺着出图流程一路查：800T 自己的胶片曲线把纯白压到了亮度 232，而红晕从 233 才开始算——差 1，所以从 V9 起 800T 的红晕一次都没触发过。400D 的白在 253，够得着。',
      '机主换 400D 对着灯一拍：有红晕。原因坐实。V22 只修门槛：给 800T 一张跟着它白点走的门槛表，其他胶片出图和 V21 逐字节相同。机主刷完：「现在OK了」。'],
     [('灯都已经过曝很严重的情况，都看不到红晕', '机主 · 800T 曝光补偿 +3'), ('400D有', '机主 · 对照实拍'), ('现在OK了', '机主 · V22')], '800T 白点 Y ≈ 232，红晕门槛 233 起 → 差 1\nV22：800T 门槛 212 起、229 满\n800T + 常用设置 345M → 372M（V19 过热时 601M）',
     [('boom', '差 1：一个亮度值让红晕从 V9 到 V21 一直没出现。', '镜头：亮度直方图卡在 232，门槛线画在 233。'),
      ('joy', '换一卷 400D 拍一张，就把猜测变成了证据。', '镜头：800T 与 400D 同一盏灯并排。')]),
]

BEATS = [
    ('boom', 'V5 条码', '相机不会说话，就让它在屏幕上打条码；一张照片破案（894,176 字节）。'),
    ('boom', 'V6 花屏', '电脑里 40 项全过，真机花屏、按键全死，拔卡才救回来。'),
    ('boom', 'V37 黑屏', '镜头伸缩、屏幕不亮，「上＋播放」救回：「恢复了，现在正常了」。'),
    ('boom', 'V47 变砖', '救过两次命的组合键第三次不灵；全片的转折点。'),
    ('boom', '虚拟相机', '为了不再变砖，在电脑里拼出一台 GR IIIx，6000 万步逐块对比。'),
    ('boom', '数闪烁', '让机主「数一下闪了几次」：5、6 次。'),
    ('boom', '自己拍照', 'V15 开机重启后相机自己拍了一张，有快门声。'),
    ('boom', '剥洋葱', '一天五版、四次换挂点，一直挖到快门最底层。'),
    ('boom', '过热', '外观全验证过，相机却在第 12 张左右热了。'),
    ('joy', '宽银幕', '老 GR 拍出 2.35:1（4928×2096）。'),
    ('joy', '第一卷 Portra', 'IIIx 第一次出自己的胶片色，饱和度 69 / 56。'),
    ('joy', '「完美」', '从「闪了 5、6 次」到「一下都不闪了，完美」。'),
    ('joy', '一卷 36 张', '把数码相机变慢：拍满才能回看。'),
    ('joy', '砍掉一半', '画面逐像素不变，计算量 601M → 272M。'),
    ('joy', 'Fn 框', '一段手机视频定位到第 45 号视图，「刷好了，Fn 框不出来了」。'),
    ('boom', '差 1', '800T 的白只有 232，红晕门槛 233：从 V9 起红晕一次都没出过。'),
    ('joy', '彩蛋', '固件里留给拆包人的一段话。'),
]


def entry(e):
    date, wk, title, tags, paras, quotes, num, pts = e
    h = (f'<div class="ent"><div><div class="d">{date}</div><div class="w">{esc(wk)}</div></div><div>'
         f'<h3>{esc(title)}</h3><div>{"".join(f"<span class=tag>{esc(t)}</span>" for t in tags)}</div>')
    h += ''.join(f'<p>{esc(p)}</p>' for p in paras)
    h += ''.join(f'<div class="q">「{esc(q)}」<b>— {esc(s)}</b></div>' for q, s in quotes)
    if num:
        h += f'<div class="num">{esc(num).replace(chr(10), "<br>")}</div>'
    for k, t, s in pts:
        lab = '爆点' if k == 'boom' else '爽点'
        h += (f'<div class="bp {k}"><span class="k">{lab}</span>{esc(t)}'
              + (f'<span class="s">{esc(s)}</span>' if s else '') + '</div>')
    return h + '</div></div>'


def lines(t, per=39):
    return -(-len(t) // per)


def weight(e):
    """估算一条的高度（毫米）。正文栏约 125mm 宽，9pt 一行约 39 个汉字、5.4mm。"""
    _, _, _, _, paras, quotes, num, pts = e
    h = 17.0
    h += sum(lines(p) * 5.4 + 1.6 for p in paras)
    h += sum(lines(q + s, 44) * 5.2 + 3.4 for q, s in quotes)
    if num:
        h += (num.count('\n') + 1) * 5.0 + 6
    h += sum(lines(t, 40) * 5.2 + (lines(s, 50) * 4.6 if s else 0) + 7 for _, t, s in pts)
    return h


def pages(entries, head, head_h=38, cap=268):
    out, cur, w = [], head, head_h
    for e in entries:
        x = weight(e)
        if w + x > cap and cur != head:
            out.append(cur)
            cur, w = '', 0
        cur += entry(e)
        w += x
    out.append(cur)
    return out


def build():
    d = Doc('AWWW 开发日记 详细版', 'AWWW 相机 · 开发日记（详细版）')
    d.page("""
<div style="position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center">
  <img src="assets/stamp.png" style="width:40mm;margin-bottom:20mm;opacity:.92">
  <div style="font-size:8.5pt;font-weight:600;color:#a8823f;letter-spacing:3pt;margin-bottom:5mm">DEVELOPMENT JOURNAL · DIRECTOR'S CUT</div>
  <div style="font-size:40pt;font-weight:600;letter-spacing:-1pt">开发日记 · 详细版</div>
  <div style="font-size:13pt;color:#6e6e73;margin-top:4mm;font-weight:300">从初代 GR 到 GR IIIx，七十二个版本</div>
</div>
<div style="position:absolute;left:20mm;right:20mm;bottom:20mm;display:flex;justify-content:space-between;font-size:8.5pt;color:#86868b">
  <div>写给做视频的自己</div><div>2026.10.11 — 2026.12.01</div></div>""", 'cover', footer=False)

    d.page("""<p class="eyebrow">HOW TO READ</p><h1>怎么用这本日记</h1>
<p class="lead">按日期写，每一天都尽量留下当时的版本号、数字和机主原话。可以直接拿来做视频的地方单独标了出来。</p>
<div class="bp boom"><span class="k">爆点</span>翻车、反转、悬念：黑屏、变砖、花屏、相机自己拍照、过热。适合做开头钩子和中段冲突。</div>
<div class="bp joy"><span class="k">爽点</span>解决、逆转、成就：一张照片破案、「完美」、计算量砍半。适合做高潮和结尾。</div>
<div class="q">「机主原话」<b>— 谁、在哪一版说的</b></div>
<div class="num">灰底等宽字 = 当时量出来的数字</div>
<p class="small" style="margin-top:3mm">每条爆点 / 爽点下面的小字是镜头建议，素材大多在 reports 文件夹和机主手机里（照片、录屏）。全书最后两页是爆点清单和一个可以直接用的叙事骨架。</p>
<div class="rule"></div>
<div class="grid3" style="gap:8mm 6mm">
<div><div class="stat">52</div><div class="statl">天，10.11 到 12.01</div></div>
<div><div class="stat">49</div><div class="statl">个初代 GR 版本</div></div>
<div><div class="stat">23</div><div class="statl">个 GR IIIx 放行版本</div></div>
<div><div class="stat">3</div><div class="statl">次 GR1 黑屏（V37、V42、V47）</div></div>
<div><div class="stat">6000 万</div><div class="statl">步 IIIx 整机仿真对比</div></div>
<div><div class="stat">-55%</div><div class="statl">V20 常用设置计算量</div></div></div>""")

    head1 = ('<p class="eyebrow">PART 1 · RICOH GR (2013)</p><h1 style="font-size:24pt">第一部分　初代 GR</h1>'
             '<p class="chap">10 月 11 日到 11 月 26 日。一台 2013 年的老 GR，从九宫格菜单做到胶片工作台，49 个版本，三次黑屏，最后一次没救回来。</p>')
    for p in pages(GR1, head1):
        d.page(p)
    head2 = ('<p class="eyebrow">PART 2 · RICOH GR IIIx</p><h1 style="font-size:24pt">第二部分　GR IIIx</h1>'
             '<p class="chap">11 月 24 日到 12 月 1 日。带着变砖的教训换到 GR IIIx：先在电脑里造一台相机，每一版都完整验证，再由机主说「放行」。八天，22 个放行版本。</p>')
    for p in pages(IIIX, head2):
        d.page(p)

    rows = ''.join(f'<tr><td><span class="pill {"pb" if k == "boom" else "pj"}">{"爆" if k == "boom" else "爽"}</span> {esc(a)}</td><td>{esc(b)}</td></tr>'
                   for k, a, b in BEATS)
    d.page(f"""<p class="eyebrow">FOR THE VIDEO</p><h1 style="font-size:24pt">爆点 / 爽点清单</h1>
<table class="bt"><tr><th style="width:34mm">节点</th><th>一句话</th></tr>{rows}</table>""")

    d.page("""<p class="eyebrow">FOR THE VIDEO</p><h1 style="font-size:24pt">一个叙事骨架</h1>
<ol class="steps">
<li><b>钩子（0:00）</b>电源灯常亮、屏幕全黑的 GR1。「这台相机，被我刷成了砖。」</li>
<li><b>倒叙（起）</b>10 月 11 日，一台 2013 年的 GR 和一个念头。九宫格、宽银幕，越改越大胆。</li>
<li><b>第一次翻车</b>V5 屏幕条码破案、V6 花屏拔卡、V37 黑屏靠组合键救回——每次都有惊无险。</li>
<li><b>坠落</b>V47：组合键不灵了。复盘那段「升级画面也在改动范围里」。</li>
<li><b>转折</b>换到 GR IIIx，定规矩：未放行_勿刷；先在电脑里造一台相机，6000 万步对比。</li>
<li><b>爬坡</b>第一卷 Portra → 闪了 5、6 次 → 「一下都不闪了，完美」 → 一卷 36 张。</li>
<li><b>最后的怪物</b>快门拦不住、相机自己拍照、四次换挂点挖到最底层；然后是过热。</li>
<li><b>收尾（爽）</b>画面一个像素不变，计算量 601M → 272M；Fn 框消失；「刷好了」；最后补上 800T 的红晕。最后一镜：固件里留给拆包人的那段话。</li>
</ol>
<div class="note warn" style="margin-top:6mm"><p style="margin:0">发布前注意：KB*.ADJ、备份 ZIP、固件转储和样片都是私人的，不要出现在画面里；原厂 1.60 固件只能自用，公开分享前从包里拿掉。</p></div>
<div style="position:absolute;left:20mm;right:20mm;bottom:30mm;text-align:center"><img src="assets/stamp.png" style="width:20mm;opacity:.9">
<p class="small" style="margin-top:3mm">爱物为玩 · 2026</p></div>""")
    return d


def main():
    A.mkdir(parents=True, exist_ok=True)
    for n in ('stamp.png', 'wordmark.png'):
        shutil.copy2(LAB / 'work/v21/manual/assets' / n, A / n)
    M21.CSS += CSS_EXTRA
    doc = build()
    h = OUT / 'diary_long.html'
    h.write_text(doc.html())
    pdf = OUT / 'diary_long.pdf'
    subprocess.run([str(M21.tool('html2pdf')), str(h), str(pdf)], check=True, timeout=300)
    print(pdf.relative_to(LAB), len(doc.pages), '页')


if __name__ == '__main__':
    main()
