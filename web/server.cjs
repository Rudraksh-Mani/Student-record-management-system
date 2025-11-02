const express = require("express");
const fs = require("fs");
const path = require("path");

const app = express();
const PORT = 3000;
const DATA_FILE = "students.json";

app.use(express.json());
app.use(express.static(path.join(__dirname)));

app.get("/students", (req, res) => {
  if (!fs.existsSync(DATA_FILE)) fs.writeFileSync(DATA_FILE, "[]");
  const data = JSON.parse(fs.readFileSync(DATA_FILE));
  res.json(data);
});

app.post("/students", (req, res) => {
  const student = req.body;
  let data = [];
  if (fs.existsSync(DATA_FILE)) data = JSON.parse(fs.readFileSync(DATA_FILE));
  const existing = data.find((s) => s.rollNo === student.rollNo);
  if (existing) {
    return res.status(400).json({ message: "Roll number already exists!" });
  }
  data.push(student);
  fs.writeFileSync(DATA_FILE, JSON.stringify(data, null, 2));
  res.json(student);
});

app.put("/students/:rollNo", (req, res) => {
  const rollNo = req.params.rollNo;
  let data = JSON.parse(fs.readFileSync(DATA_FILE));
  const index = data.findIndex((s) => s.rollNo === rollNo);
  if (index === -1) return res.status(404).send("Student not found");
  data[index] = req.body;
  fs.writeFileSync(DATA_FILE, JSON.stringify(data, null, 2));
  res.json(data[index]);
});

app.delete("/students/:rollNo", (req, res) => {
  const rollNo = req.params.rollNo;
  let data = JSON.parse(fs.readFileSync(DATA_FILE));
  data = data.filter((s) => s.rollNo !== rollNo);
  fs.writeFileSync(DATA_FILE, JSON.stringify(data, null, 2));
  res.sendStatus(200);
});

app.listen(PORT, () =>
  console.log(`🚀 Server running on http://localhost:${PORT}`)
);
