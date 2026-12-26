// 榫卯图鉴数据：名称、类别、用途与受力原理均为科普性概括
const joints = [
  {
    id: "dovetail",
    name: "燕尾榫",
    mark: "燕",
    pinyin: "yàn wěi sǔn",
    category: "interlock",
    categoryName: "抗拉互锁",
    alias: "燕尾接合",
    place: "箱柜转角、抽屉侧板",
    tagline: "越拉，越紧。",
    summary: "榫头外宽内窄，形似燕尾。向外拉时，斜面把力传到卯眼两壁，反而越咬越牢。",
    principle: "宽大的榫头卡在斜收的卯口里，把拉力变成对卯壁的挤压。它特别适合经常拉推、又不能松脱的箱柜和抽屉。",
    note: "斜度要相让，宽一分则胀，窄一分则松。"
  },
  {
    id: "silver-ingot",
    name: "银锭榫",
    mark: "锭",
    pinyin: "yín dìng sǔn",
    category: "interlock",
    categoryName: "抗拉互锁",
    alias: "蝴蝶榫、银锭扣",
    place: "木板拼缝、案面、裂缝加固",
    tagline: "一枚木键，牵住两片板。",
    summary: "在拼板接缝处嵌入一枚两头宽、中间窄的蝴蝶形木键，把相邻木板锁在一起。",
    principle: "木键两端宽、腰部收窄，正好卡住槽口。木板想沿拼缝张开时，斜面会把它拦住。",
    note: "木键的纹理走向与嵌入深浅，都要和面板相宜。"
  },
  {
    id: "mitered-corner",
    name: "格角榫",
    mark: "角",
    pinyin: "gé jiǎo sǔn",
    category: "corner",
    categoryName: "转角交接",
    alias: "斜角榫",
    place: "桌案、椅几、镜框转角",
    tagline: "一条斜线，拼出方正。",
    summary: "两根框材各切出 45° 斜角，内部用榫舌相接；外角方正，木材端面被藏进框里。",
    principle: "斜肩让外角闭合，内部榫舌负责定位和抗扭。外表面看不到木材端纹，边线更利落。",
    note: "斜肩差一点，外角就张一条亮缝；先画准，再下锯。"
  },
  {
    id: "zongjiao",
    name: "粽角榫",
    mark: "粽",
    pinyin: "zòng jiǎo sǔn",
    category: "corner",
    categoryName: "转角交接",
    alias: "三角齐尖",
    place: "桌、柜等四面平家具的角部",
    tagline: "三材相会，六个斜角。",
    summary: "腿足与两个方向的边框在同一角部相交，材端斜肩相抱；三个面都呈 45° 格角线。",
    principle: "三根方材在一点会合，榫舌、斜肩和卯眼彼此约束，把角部合成一个整体，对加工精度要求较高。",
    note: "先想清每根料谁让谁，再动手。"
  },
  {
    id: "wedge-pin",
    name: "楔钉榫",
    mark: "楔",
    pinyin: "xiē dīng sǔn",
    category: "lap",
    categoryName: "搭接接长",
    alias: "楔钉接合",
    place: "圈椅扶手、圆形家具边框",
    tagline: "两材相抱，一钉定心。",
    summary: "两根圆材各去一半后交叠，拼合妥当，再从销孔打入一枚楔钉，把两段锁住。",
    principle: "两片半榫先限定上下左右，楔钉再挡住沿长度方向的拉脱，能保留弯材流畅的外观。",
    note: "半榫要交叠服帖，楔钉才真正锁得住。"
  },
  {
    id: "cross-lap",
    name: "十字搭接榫",
    mark: "十",
    pinyin: "shí zì dā jiē sǔn",
    category: "lap",
    categoryName: "搭接接长",
    alias: "十字刻半榫",
    place: "桌案枨子、窗棂、格栅",
    tagline: "各让一半，便在同一平面。",
    summary: "两根方材十字相交，各自在交接处刻去一半厚度，一上一下扣合，表面就能保持平齐。",
    principle: "两材各承担一半截面，横竖互相牵制。开槽会削弱局部断面，槽口要避开节疤并宜留有余地。",
    note: "刻半不是削薄，槽底要平、槽口要正。"
  }
];

// 文化小测题库：answer 是 options 中正确答案的下标（从 0 开始）
const quizQuestions = [
  {
    question: "榫卯中的“榫”指的是什么？",
    options: ["构件上凸出的部分", "构件上凹进的眼", "起找平作用的石础", "加固用的铁钉"],
    answer: 0,
    explain: "凸为榫，凹为卯。榫头插入卯眼，两块木料不靠铁钉也能咬合。"
  },
  {
    question: "燕尾榫的榫头外宽内窄，向外拉时会怎样？",
    options: ["越拉越紧", "越拉越松", "榫头会变长", "木纹会变直"],
    answer: 0,
    explain: "梯形的斜面把拉力转化为对卯壁的挤压，所以燕尾榫越拉越紧。"
  },
  {
    question: "楔钉榫中间的“楔钉”主要起什么作用？",
    options: ["锁住两片半榫，防止脱开", "增加木料重量", "代替木材年轮", "只起装饰作用"],
    answer: 0,
    explain: "两片半榫先相互抱合，穿过销孔的楔钉再把它们扣在一起，圈椅扶手常见这种做法。"
  },
  {
    question: "“墙倒屋不塌”主要因为传统木构架的什么特点？",
    options: ["墙承担全部屋顶重量", "柱、梁、枋组成承重骨架，墙多作围护", "所有木构件都用铁钉固定", "屋顶越重越稳"],
    answer: 1,
    explain: "传统木构架以柱梁体系承重，墙体通常不承担主要屋架荷载；但墙对整体稳定也有贡献，并非可以随意拆掉。"
  },
  {
    question: "斗拱位于屋檐下，它的主要结构作用更接近哪一项？",
    options: ["挑出屋檐，把屋面荷载传给柱梁", "只用来悬挂灯笼", "直接嵌入台基下方", "替代全部屋瓦"],
    answer: 0,
    explain: "斗与拱层层相叠，向外出挑、向内收拢，把深远的屋檐托住并把荷载向下分散。"
  },
  {
    question: "《营造法式》是哪个时期官方颁行的建筑技术著作？",
    options: ["唐代", "北宋", "元代", "清代"],
    answer: 1,
    explain: "北宋崇宁二年（1103 年）颁行，由李诫组织编修，系统总结了当时的建筑做法。"
  }
];
