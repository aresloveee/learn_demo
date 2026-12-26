# 木构之间

《Web前端程序设计》期末作品：一个介绍中国榫卯与木构文化的小网站。

## 页面

| 页面 | 文件 | 内容 |
| --- | --- | --- |
| 首页 | `index.html` | 主题介绍、燕尾榫示意图、入口卡片 |
| 榫卯图鉴 | `pages/atlas.html` | 6 种榫卯，可搜索、分类筛选、查看详情弹窗 |
| 木构小识 | `pages/basics.html` | 木构架、斗拱、台基与历史小知识 |
| 文化小测 | `pages/quiz.html` | 6 道单选题，即时判卷并显示解析与成绩 |

## 交互

1. 图鉴：关键词搜索 + 分类筛选，无结果时显示提示，可重置。
2. 图鉴：点击“查看详情”打开原生 `<dialog>` 弹窗。
3. 小测：逐题作答，立即判断对错、显示解析、累计得分，可重新测试。

## 运行

直接双击 `index.html` 即可。也可以用本地服务器：

```powershell
python -m http.server 8080
```

访问 `http://127.0.0.1:8080/`。

## 结构

```text
木构之间/
├── index.html
├── pages/
│   ├── atlas.html
│   ├── basics.html
│   └── quiz.html
├── css/style.css
├── js/
│   ├── data.js
│   ├── atlas.js
│   └── quiz.js
├── images/
│   ├── favicon.svg
│   ├── hero-joint.svg
│   └── hall.svg
└── README.md
```

使用 HTML5、CSS3 和原生 JavaScript，无框架、无构建工具、无外部资源。页面内容为学习性整理，插画为原理示意。
