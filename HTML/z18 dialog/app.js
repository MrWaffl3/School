const box = document.getElementById("box");
const par = document.getElementById("par");
const inputHolder = document.getElementById("inputHolder");
const button = document.getElementById("btn");

window.nowyDialog = function ({ info, inputType, buttonDesc, action }) {
  box.style.display = "flex";
  par.innerText = info;

  let input = document.createElement("input");

  switch (inputType) {
    case types.PASSWORD:
      input.type = "password";
      break;
  }

  inputHolder.appendChild(input);

  button.innerText = buttonDesc;
  button.addEventListener("click", action);
};

const types = {
  PASSWORD: 0,
  TEXT: 1,
  DATE: 2,
};

function b1() {
  nowyDialog({
    info: "Wprowadź hasło użytkownika",
    inputType: types.PASSWORD,
    buttonDesc: "Potwierdź",
    action: wpisano,
  });
}

function wpisano(text) {
  alert("Podane dane " + text);
}
