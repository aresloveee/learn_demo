// 榫卯图鉴：关键词搜索 + 分类筛选 + 原生弹窗
const grid = document.getElementById("jointGrid");
const emptyState = document.getElementById("emptyState");
const resultCount = document.getElementById("resultCount");
const searchInput = document.getElementById("searchInput");
const filterButtons = document.querySelectorAll(".filter-chip");
const dialog = document.getElementById("jointDialog");

let currentCategory = "all";
let keyword = "";

// 把数据中所有可搜索的文字拼成一段，中文和拼音都能直接查找
function searchText(item) {
  return [
    item.name, item.pinyin, item.alias, item.categoryName,
    item.place, item.tagline, item.summary, item.principle
  ].join(" ").toLowerCase();
}

// 根据当前分类和关键词筛选，再生成所有卡片
function renderJoints() {
  const list = joints.filter(function (item) {
    const matchCategory = currentCategory === "all" || item.category === currentCategory;
    const matchKeyword = keyword === "" || searchText(item).includes(keyword);
    return matchCategory && matchKeyword;
  });

  grid.innerHTML = list.map(function (item) {
    return `
      <article class="joint-card" data-category="${item.category}">
        <div class="joint-card__head">
          <span class="joint-card__mark" aria-hidden="true">${item.mark}</span>
          <span class="joint-card__cat">${item.categoryName}</span>
        </div>
        <div class="joint-card__body">
          <h2>${item.name}</h2>
          <span class="joint-card__py">${item.pinyin}</span>
          <p class="joint-card__tagline">${item.tagline}</p>
          <p class="joint-card__desc">${item.summary}</p>
          <button class="detail-btn" type="button" data-id="${item.id}">查看详情 →</button>
        </div>
      </article>
    `;
  }).join("");

  // 没有任何结果时，显示空状态与清除按钮
  const isEmpty = list.length === 0;
  emptyState.hidden = !isEmpty;
  resultCount.textContent = (keyword || currentCategory !== "all")
    ? "找到 " + list.length + " 件榫卯"
    : "共 " + list.length + " 件榫卯";
}

// 将一件榫卯的数据填入弹窗
function openDialog(id) {
  const item = joints.find(function (joint) { return joint.id === id; });
  if (!item) return;

  document.getElementById("dialogCategory").textContent = item.categoryName;
  document.getElementById("dialogName").textContent = item.name;
  document.getElementById("dialogAlias").textContent = "又称：" + item.alias;
  document.getElementById("dialogTagline").textContent = item.tagline;
  document.getElementById("dialogSummary").textContent = item.summary;
  document.getElementById("dialogPlace").textContent = item.place;
  document.getElementById("dialogPrinciple").textContent = item.principle;
  document.getElementById("dialogNote").textContent = item.note;
  dialog.showModal();
}

function resetFilters() {
  keyword = "";
  currentCategory = "all";
  searchInput.value = "";
  filterButtons.forEach(function (button) {
    button.setAttribute("aria-pressed", String(button.dataset.category === "all"));
  });
  renderJoints();
}

// 搜索：每次输入都重新筛选
searchInput.addEventListener("input", function () {
  keyword = searchInput.value.trim().toLowerCase();
  renderJoints();
});

// 分类：同一时间只有一个分类被选中
filterButtons.forEach(function (button) {
  button.addEventListener("click", function () {
    currentCategory = button.dataset.category;
    filterButtons.forEach(function (other) {
      other.setAttribute("aria-pressed", String(other === button));
    });
    renderJoints();
  });
});

// 点卡片上的“查看详情”，通过 data-id 找到对应数据
grid.addEventListener("click", function (event) {
  const button = event.target.closest(".detail-btn");
  if (button) openDialog(button.dataset.id);
});

document.getElementById("resetBtn").addEventListener("click", function () {
  resetFilters();
  searchInput.focus();
});

document.getElementById("dialogClose").addEventListener("click", function () {
  dialog.close();
});

document.getElementById("dialogOk").addEventListener("click", function () {
  dialog.close();
});

// 点在弹窗外的遮罩上也能关闭
dialog.addEventListener("click", function (event) {
  if (event.target === dialog) dialog.close();
});

renderJoints();
