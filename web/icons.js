const icons={
 logo:'<rect x="4" y="4.5" width="19" height="15" rx="4" fill="currentColor" stroke="none"/><path d="M5 6l8.4 6.5L22 6M2 12h5M1 16h6" stroke="#10141a" stroke-width="1.7"/><path d="M1 10h5M1 14h4M2 18h4" stroke-width="1.35"/>',
 wifi:'<path d="M2 8q10-9 20 0M5.5 12q6.5-6 13 0M9 16q3-3 6 0"/><circle cx="12" cy="19" r="1" fill="currentColor"/>',
 audio:'<path d="M3 9h4l5-4v14l-5-4H3zM16 9q3 3 0 6M19 6q6 6 0 12"/>',mute:'<path d="M3 9h4l5-4v14l-5-4H3zM16 10l5 5m0-5-5 5"/>',
 swap:'<path d="M3 8h17l-4-4M21 16H4l4 4"/>',admin:'<circle cx="12" cy="8" r="4"/><path d="M4 21q0-7 8-7t8 7"/>',
 grid:[3,13].flatMap(x=>[3,13].map(y=>'<rect x="'+x+'" y="'+y+'" width="8" height="8" rx="2"/>')).join(''),
 mini:[3,10,17].flatMap(x=>[3,10,17].map(y=>'<rect x="'+x+'" y="'+y+'" width="4" height="4" rx=".7" fill="currentColor" stroke-width=".8"/>')).join(''),
 clock:'<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/>',box:'<path d="M3 7l9-5 9 5v10l-9 5-9-5zM3 7l9 5 9-5M12 12v10M8 5l9 5"/>',
 check:'<circle cx="12" cy="12" r="9"/><path d="m8 12 3 3 5-6"/>',
 filter:'<path d="M3 7h8m5 0h5M3 17h3m5 0h10"/><circle cx="13.5" cy="7" r="2.5"/><circle cx="8.5" cy="17" r="2.5"/>',
 chat:'<path d="M5 18l-2 3V7q0-4 4-4h10q4 0 4 4v7q0 4-4 4zM8 9h8m-8 4h5"/>',
 report:'<path d="M5 4q0-2 2-2h8l5 5v13q0 2-2 2H7q-2 0-2-2zM14 3v5h5M9 17v-2m3 2v-6m3 6v-4"/>',
 more:'<path stroke-width="4" d="M5 12h.01M12 12h.01M19 12h.01"/>',cross:'<path d="M6 6l12 12M18 6 6 18"/>',arrow:'<path d="M4 12h16m-7-7 7 7-7 7"/>',warn:'<path d="M10 4q2-3 4 0l8 14q1 3-2 3H4q-3 0-2-3zM12 9v4m0 4h.01"/>',bell:'<path d="M4 17q2-3 2-8a6 6 0 0112 0q0 5 2 8zM10 21h4"/>'
}
function icon(key){
 const node=document.createElementNS('http://www.w3.org/2000/svg','svg');
 node.setAttribute('viewBox','0 0 24 24');node.setAttribute('aria-hidden','true');
 node.innerHTML=icons[key];return node;
}
function iconButton(id,key,label,show=false){
 const b=$(id);b.replaceChildren(icon(key));b.title=label;b.setAttribute('aria-label',label);
 if(show)b.append(label);
}
