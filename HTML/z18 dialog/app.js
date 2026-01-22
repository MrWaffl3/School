const box = document.getElementById("box");
const par = document.getElementById("par");
const inputHolder = document.getElementById("inputHolder");
const button = document.getElementById("btn");
const cancel = document.getElementById("cancel");

window.nowyDialog = function ({ info, inputType, buttonDesc, action }) {
  box.style.display = "flex";
  par.innerText = info;

  inputHolder.innerHTML = "";

  let input = document.createElement("input");

  switch (inputType) {
    case types.PASSWORD:
      input.type = "password";
      break;
    case types.TEXT:
      input.type = "text";
      break;
    case types.DATE:
      input.type = "date";
      break;
    case types.FILE:
      input.type = "file";
      break;
  }

  inputHolder.appendChild(input);

  button.innerText = buttonDesc;

  button.onclick = () => {
    action(inputType === types.FILE ? input.files[0] : input.value);

    ukryj();
  };
};

cancel.addEventListener("click", () => {
  box.style.display = "none";
});

const types = {
  PASSWORD: 0,
  TEXT: 1,
  DATE: 2,
  FILE: 3,
};

function b1() {
  nowyDialog({
    info: "Wprowadź nazwe użytkownika",
    inputType: types.TEXT,
    buttonDesc: "Potwierdź",
    action: wpisano,
  });
}

function b2() {
  nowyDialog({
    info: "Wprowadź hasło użytkownika",
    inputType: types.PASSWORD,
    buttonDesc: "Potwierdź",
    action: wpisano,
  });
}

function b3() {
  nowyDialog({
    info: "Podaj date urodzenia",
    inputType: types.DATE,
    buttonDesc: "Zapisz",
    action: wpisano,
  });
}

function b4() {
  nowyDialog({
    info: "Prześlij CV",
    inputType: types.FILE,
    buttonDesc: "Zapisz",
    action: wpisano,
  });
}

function wpisano(data) {
  if (data instanceof File) {
    alert("Plik: " + data.name);
  } else {
    alert("Podane dane: " + data);
  }
}

function ukryj() {
  box.style.display = "none";
}
