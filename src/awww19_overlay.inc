@ tools/pages19.py 生成（design_v10.overlays + 收藏空页右下角徽章），别手改
    .equ OV_COUNT, 62
    .equ OV_TAB_FAV, 0
    .equ OV_STAR_ON, 1
    .equ OV_STAR_OFF, 2
    .equ OV_BADGE_ON, 3
    .equ OV_BADGE_OFF, 4
    .equ OV_FAV_EMPTY, 5
    .equ OV_DIG, 6            @ + 格子 x 10 + 数字（格子 0..3 = 当前十位、个位、总数十位、个位）
    .equ OV_HEX, 46           @ + 0..15，诊断用，画在指定位置
    .equ HEX_W, 10
    .equ HEX_H, 18
