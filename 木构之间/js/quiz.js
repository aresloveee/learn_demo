// 文化小测：逐题作答、即时判卷、累计得分、显示成绩
const LETTERS = ["A", "B", "C", "D"];

const startScreen = document.getElementById("startScreen");
const quizScreen = document.getElementById("quizScreen");
const resultScreen = document.getElementById("resultScreen");
const progressText = document.getElementById("progressText");
const scoreText = document.getElementById("scoreText");
const progressBar = document.getElementById("progressBar");
const progressFill = document.getElementById("progressFill");
const questionText = document.getElementById("questionText");
const optionsBox = document.getElementById("options");
const explanation = document.getElementById("explanation");
const verdict = document.getElementById("verdict");
const explainText = document.getElementById("explainText");
const nextBtn = document.getElementById("nextBtn");

let current = 0;       // 当前题号（从 0 开始）
let score = 0;         // 已答对的题数
let answered = false;  // 当前题是否已经作答

function startQuiz() {
  current = 0;
  score = 0;
  answered = false;
  startScreen.hidden = true;
  resultScreen.hidden = true;
  quizScreen.hidden = false;
  renderQuestion();
}

// 显示当前题目和四个选项
function renderQuestion() {
  const item = quizQuestions[current];
  const total = quizQuestions.length;

  progressText.textContent = "第 " + (current + 1) + " / " + total + " 题";
  scoreText.textContent = "已答对 " + score + " 题";
  progressBar.setAttribute("aria-valuemax", String(total));
  progressBar.setAttribute("aria-valuenow", String(current));
  progressFill.style.width = (current / total * 100) + "%";

  questionText.textContent = item.question;
  optionsBox.innerHTML = item.options.map(function (text, index) {
    return '<button class="option" type="button" data-index="' + index + '">' +
      '<span class="option__letter" aria-hidden="true">' + LETTERS[index] + '</span>' +
      '<span>' + text + '</span></button>';
  }).join("");

  explanation.hidden = true;
  explanation.classList.remove("is-wrong");
  questionText.focus({ preventScroll: true });
}

// 选中一个答案后：锁定选项、标出对错、显示解析
function chooseAnswer(index) {
  if (answered) return;
  answered = true;

  const item = quizQuestions[current];
  const isCorrect = index === item.answer;
  if (isCorrect) score += 1;

  const buttons = optionsBox.querySelectorAll(".option");
  buttons.forEach(function (button, i) {
    button.disabled = true;
    if (i === item.answer) button.classList.add("is-correct");
    if (i === index && !isCorrect) button.classList.add("is-wrong");
  });

  scoreText.textContent = "已答对 " + score + " 题";
  progressFill.style.width = ((current + 1) / quizQuestions.length * 100) + "%";
  progressBar.setAttribute("aria-valuenow", String(current + 1));

  explanation.hidden = false;
  explanation.classList.toggle("is-wrong", !isCorrect);
  verdict.textContent = isCorrect ? "答对了！" : "答错了，正确答案是 " + LETTERS[item.answer] + "。";
  explainText.textContent = item.explain;
  nextBtn.textContent = current === quizQuestions.length - 1 ? "查看成绩 →" : "下一题 →";
  nextBtn.focus({ preventScroll: true });
}

function nextQuestion() {
  if (!answered) return;
  if (current < quizQuestions.length - 1) {
    current += 1;
    answered = false;
    renderQuestion();
  } else {
    finishQuiz();
  }
}

// 答完全部题目后，根据得分给出称号和一句评语
function finishQuiz() {
  quizScreen.hidden = true;
  resultScreen.hidden = false;
  document.getElementById("resultScore").textContent = String(score);

  let title = "刚刚入门";
  let message = "别着急，先到图鉴里认一认，再到小识里读一读，回来一定比这次更好。";
  if (score === quizQuestions.length) {
    title = "榫卯小达人";
    message = "全都答对了！你不仅记住了名字，也读懂了它们背后的道理。";
  } else if (score >= 4) {
    title = "木作小学徒";
    message = "多数题都答对了。再回图鉴或小识看一遍，下一次就能拿满分。";
  }

  document.getElementById("resultTitle").textContent = title;
  document.getElementById("resultMessage").textContent = message;
  const resultTitle = document.getElementById("resultTitle");
  resultTitle.setAttribute("tabindex", "-1");
  resultTitle.focus({ preventScroll: true });
}

document.getElementById("startBtn").addEventListener("click", startQuiz);
document.getElementById("retryBtn").addEventListener("click", startQuiz);
nextBtn.addEventListener("click", nextQuestion);

optionsBox.addEventListener("click", function (event) {
  const button = event.target.closest(".option");
  if (button) chooseAnswer(Number(button.dataset.index));
});
