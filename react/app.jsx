import React, { useState } from "react";

const advices = [
  "If you can’t convince them, confuse them!",
  "Always give 100% — except when donating blood.",
  "Don’t sweat the petty things and don’t pet the sweaty things.",
  "If at first you don’t succeed, skydiving is not for you."
];

export default function BadAdvice() {
  const [advice, setAdvice] = useState("Click below for bad advice!");

  function giveAdvice() {
    const randomAdvice = advices[Math.floor(Math.random() * advices.length)];
    setAdvice(randomAdvice);
  }

  return (
    <div style={{ padding: "20px", fontFamily: "Arial", textAlign: "center" }}>
      <h1>Bad Advice Generator</h1>
      <p style={{ fontSize: "1.2em" }}>{advice}</p>
      <button onClick={giveAdvice} style={{ padding: "10px 20px", fontSize: "1em" }}>
        Give Me Bad Advice
      </button>
    </div>
  );
}
