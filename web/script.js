const form = document.getElementById("studentForm");
const tableBody = document.querySelector("#studentTable tbody");
const searchBox = document.getElementById("searchBox");
let students = [];
let editingRoll = null;

// Fetch students from backend
async function fetchStudents() {
  const res = await fetch("/students");
  students = await res.json();
  renderTable(students);
  updateChart();
}

// Render table
function renderTable(data) {
  tableBody.innerHTML = "";
  data.forEach((s) => {
    const tr = document.createElement("tr");
    tr.innerHTML = `
      <td>${s.rollNo}</td>
      <td>${s.name}</td>
      <td>${s.department}</td>
      <td>${s.marks}</td>
      <td>
        <button onclick="editStudent('${s.rollNo}')">✏️ Edit</button>
        <button onclick="deleteStudent('${s.rollNo}')">🗑️ Delete</button>
      </td>`;
    tableBody.appendChild(tr);
  });
}

// Add / Update student
form.addEventListener("submit", async (e) => {
  e.preventDefault();
  const student = {
    rollNo: document.getElementById("rollNo").value.trim(),
    name: document.getElementById("name").value.trim(),
    department: document.getElementById("department").value.trim(),
    marks: Number(document.getElementById("marks").value),
  };

  if (editingRoll) {
    await fetch(`/students/${editingRoll}`, {
      method: "PUT",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(student),
    });
    editingRoll = null;
  } else {
    await fetch("/students", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(student),
    });
  }

  form.reset();
  fetchStudents();
});

// Edit student
function editStudent(rollNo) {
  const s = students.find((st) => st.rollNo === rollNo);
  if (s) {
    document.getElementById("rollNo").value = s.rollNo;
    document.getElementById("name").value = s.name;
    document.getElementById("department").value = s.department;
    document.getElementById("marks").value = s.marks;
    editingRoll = rollNo;
  }
}

// Delete student
async function deleteStudent(rollNo) {
  if (confirm("Are you sure you want to delete this student?")) {
    await fetch(`/students/${rollNo}`, { method: "DELETE" });
    fetchStudents();
  }
}

// Search filter
function filterStudents() {
  const query = searchBox.value.toLowerCase();
  const filtered = students.filter(
    (s) =>
      s.name.toLowerCase().includes(query) ||
      s.rollNo.toLowerCase().includes(query)
  );
  renderTable(filtered);
}

// Sort
function sortBy(key) {
  students.sort((a, b) => {
    if (key === "marks") return b.marks - a.marks;
    return a[key].localeCompare(b[key]);
  });
  renderTable(students);
  updateChart();
}

// Rank list
function showRankList() {
  students.sort((a, b) => b.marks - a.marks);
  renderTable(students);
  updateChart();
}

// Chart.js – Dynamic Top 5
let chart;
function updateChart() {
  const top5 = [...students]
    .sort((a, b) => b.marks - a.marks)
    .slice(0, 5);
  const labels = top5.map((s) => s.name);
  const data = top5.map((s) => s.marks);

  const ctx = document.getElementById("topStudentsChart").getContext("2d");
  if (chart) chart.destroy();

  chart = new Chart(ctx, {
    type: "bar",
    data: {
      labels,
      datasets: [
        {
          label: "Marks",
          data,
          backgroundColor: "#ffcc70",
          borderColor: "#ffaa00",
          borderWidth: 1,
        },
      ],
    },
    options: {
      responsive: true,
      scales: {
        y: {
          beginAtZero: true,
          ticks: { color: "white" },
        },
        x: {
          ticks: { color: "white" },
        },
      },
      plugins: {
        legend: { labels: { color: "white" } },
      },
    },
  });
}

fetchStudents();
