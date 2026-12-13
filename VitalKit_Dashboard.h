// VitalKit embedded dashboard page. Keep this HTML/JS in a header to avoid Arduino .ino auto-prototype injection.
#ifndef DASHBOARD_PAGE_H
#define DASHBOARD_PAGE_H
const char DASHBOARD_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html> <html lang="en"> <head> <meta charset="UTF-8" /> <meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover" /> <title>VitalKit - Patient Health Monitor</title> <link rel="preconnect" href="https://fonts.googleapis.com" /> <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin /> <link href="https://fonts.googleapis.com/css2?family=Plus+Jakarta+Sans:wght@500;600;700;800&display=swap" rel="stylesheet" /> <style>:root{--text:#0f172a;--muted:#64748b;--blue:#2563eb;--cyan:#06b6d4;--green:#16a34a;--red:#ef4444;--green-soft:#dcfce7;--red-soft:#fee2e2;--orange-soft:#fef3c7;--blue-soft:#dbeafe;--card:rgba(255,255,255,.94);--radius:18px}*{margin:0;padding:0;box-sizing:border-box}html,body{height:100%;width:100%;overflow:hidden}body{font-family:"Plus Jakarta Sans","Segoe UI",system-ui,sans-serif;color:var(--text);background:radial-gradient(circle at 8% 10%,rgba(37,99,235,.18),transparent 30%),radial-gradient(circle at 92% 8%,rgba(6,182,212,.16),transparent 28%),linear-gradient(135deg,#eef4ff,#e8f0fe);display:flex;align-items:center;justify-content:center}.hidden{display:none!important}.viewport-wrap{aspect-ratio:15/9;width:min(100vw,calc(100vh*15/9));height:min(100vh,calc(100vw*9/15))}.app-shell{width:100%;height:100%;display:flex;overflow:hidden;background:var(--card)}.glass{background:var(--card);border:1px solid rgba(226,232,240,.9);border-radius:var(--radius);box-shadow:0 8px 24px rgba(15,23,42,.06)}.sidebar{width:210px;flex-shrink:0;background:linear-gradient(180deg,#0b1224 0%,#111827 55%,#0f172a 100%);color:#e2e8f0;display:flex;flex-direction:column;padding:18px 12px;border-right:1px solid rgba(255,255,255,.06)}.sidebar-brand{display:flex;align-items:center;gap:10px;padding:8px 10px 20px;border-bottom:1px solid rgba(255,255,255,.08);margin-bottom:14px}.sidebar-logo{width:42px;height:42px;border-radius:13px;background:linear-gradient(135deg,#f43f5e,#be123c);display:grid;place-items:center;box-shadow:0 6px 18px rgba(244,63,94,.45);flex-shrink:0}.sidebar-logo svg{width:24px;height:24px;fill:none;stroke:#fff;stroke-width:2.2;stroke-linecap:round;stroke-linejoin:round}.sidebar-brand strong{display:block;font-size:.88rem;background:linear-gradient(90deg,#fff,#fda4af);-webkit-background-clip:text;-webkit-text-fill-color:transparent;background-clip:text}.sidebar-brand span{font-size:.68rem;color:#94a3b8}.nav-label{font-size:.65rem;text-transform:uppercase;letter-spacing:.1em;color:#64748b;padding:0 10px;margin-bottom:8px}.nav{flex:1;display:flex;flex-direction:column;gap:4px}.nav-item{border:none;background:transparent;color:#cbd5e1;text-align:left;padding:10px 12px;border-radius:12px;font-size:.84rem;font-weight:700;cursor:pointer;display:flex;align-items:center;gap:10px;font-family:inherit;transition:background .15s,color .15s}.nav-item:hover{background:#1e293b;color:#fff}.nav-item.active{background:linear-gradient(90deg,#2563eb,#3b82f6);color:#fff;box-shadow:0 8px 22px rgba(37,99,235,.4)}.nav-icon-wrap{width:30px;height:30px;border-radius:9px;display:grid;place-items:center;font-size:14px;flex-shrink:0;background:rgba(255,255,255,.08)}.nav-item.active .nav-icon-wrap{background:rgba(255,255,255,.22)}.nav-text-short{display:none}.sidebar-foot{padding:12px 10px 4px;border-top:1px solid rgba(255,255,255,.08);font-size:.72rem;color:#94a3b8}.live-pill{display:flex;align-items:center;gap:7px;margin-bottom:6px;font-weight:800;color:#e2e8f0}.live-dot{width:8px;height:8px;border-radius:50%;background:var(--green);animation:pulse 1.5s infinite}.live-dot.off{background:var(--red);animation:none}@keyframes pulse{0%{box-shadow:0 0 0 0 rgba(22,163,74,.5)}75%{box-shadow:0 0 0 8px rgba(22,163,74,0)}100%{box-shadow:0 0 0 0 rgba(22,163,74,0)}}.main{flex:1;min-width:0;display:flex;flex-direction:column;background:linear-gradient(180deg,#fafbff,#f1f5f9)}.topbar{flex-shrink:0;padding:10px 16px;display:flex;justify-content:space-between;align-items:center;gap:12px;border-bottom:1px solid rgba(148,163,184,.15);background:linear-gradient(90deg,rgba(255,255,255,.98),rgba(239,246,255,.98))}.topbar h1{font-size:1.12rem;letter-spacing:-.03em;font-weight:800}.topbar p{font-size:.76rem;color:var(--muted);margin-top:2px;font-weight:600}.topbar-actions{display:flex;align-items:center;gap:10px;flex-shrink:0}.topbar-meta{text-align:right;font-size:.72rem;color:var(--muted);font-weight:700;padding-left:10px;border-left:1px solid #e2e8f0}.topbar-meta strong{display:block;color:var(--text);font-size:.86rem;font-weight:800}.acc-chip{display:flex;align-items:center;gap:7px;border:1.5px solid #e2e8f0;background:#fff;border-radius:999px;padding:5px 12px 5px 6px;font-size:.78rem;font-weight:800;cursor:pointer;font-family:inherit;color:var(--text);max-width:170px}.acc-chip span.av{width:24px;height:24px;border-radius:50%;background:linear-gradient(145deg,var(--blue),var(--cyan));color:#fff;display:grid;place-items:center;font-size:.62rem;flex-shrink:0}.acc-chip span.nm{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.sound-toggle{width:36px;height:36px;border-radius:11px;border:1.5px solid #93c5fd;background:#eff6ff;color:#2563eb;cursor:pointer;display:grid;place-items:center;flex-shrink:0}.sound-toggle.muted{opacity:.5;background:#f1f5f9;border-color:#e2e8f0;color:#64748b}.sound-toggle svg{width:18px;height:18px;stroke:currentColor;fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}.sound-toggle .sound-off{display:none}.sound-toggle.muted .sound-on{display:none}.sound-toggle.muted .sound-off{display:block}.page-area{flex:1;min-height:0;overflow:hidden;position:relative}.page{display:none;position:absolute;inset:0;overflow-y:auto;overflow-x:hidden;padding:12px 16px 16px;-webkit-overflow-scrolling:touch}.page.active{display:block;z-index:1}#page-dashboard.page.active{display:flex;flex-direction:column;overflow:hidden;padding:10px 14px 12px;background:radial-gradient(ellipse 70% 45% at 15% 0%,rgba(244,63,94,.08),transparent),radial-gradient(ellipse 60% 40% at 85% 5%,rgba(37,99,235,.1),transparent),linear-gradient(180deg,#f8faff,#eef2ff)}.btn{padding:10px 16px;border-radius:10px;border:none;font-size:.82rem;font-weight:800;cursor:pointer;font-family:inherit}.btn:disabled{opacity:.55;cursor:default}.btn-primary{background:var(--blue);color:#fff}.btn-secondary{background:#e2e8f0;color:var(--text)}.btn-danger{background:var(--red-soft);color:var(--red)}.btn-green{background:#16a34a;color:#fff}.btn-red{background:#ef4444;color:#fff}.badge{font-size:.55rem;font-weight:800;padding:3px 8px;letter-spacing:.04em;border-radius:6px}.badge.good{background:var(--green-soft);color:var(--green)}.badge.watch{background:var(--orange-soft);color:#b45309}.badge.bad{background:var(--red-soft);color:var(--red)}.badge.live{background:var(--blue-soft);color:var(--blue)}.med-dash{flex:1;min-height:0;display:flex;flex-direction:column;gap:8px}.med-status-bar{flex-shrink:0;display:flex;align-items:center;gap:8px;padding:7px 10px;border-radius:14px;background:#0f172a;color:#e2e8f0;border:1px solid #1e293b;overflow:hidden}.med-status-pill{display:flex;align-items:center;gap:7px;padding:6px 11px;border-radius:999px;font-size:.68rem;font-weight:800;letter-spacing:.05em;text-transform:uppercase;white-space:nowrap;flex-shrink:0}.live-pill-dash{background:rgba(34,197,94,.15);border:1px solid rgba(34,197,94,.35);color:#86efac}.med-status-dot{width:8px;height:8px;border-radius:50%;background:#22c55e;animation:statusPulse 2s infinite;flex-shrink:0}@keyframes statusPulse{0%,100%{opacity:1}50%{opacity:.5}}.an-pill{flex:2;min-width:0;text-transform:none;letter-spacing:0;overflow:hidden}.an-pill #anText{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.an-dot{width:9px;height:9px;border-radius:50%;flex-shrink:0;background:currentColor}.an-pill.idle{background:rgba(148,163,184,.15);border:1px solid rgba(148,163,184,.35);color:#cbd5e1}.an-pill.normal{background:rgba(34,197,94,.15);border:1px solid rgba(34,197,94,.4);color:#86efac}.an-pill.monitor{background:rgba(245,158,11,.18);border:1px solid rgba(245,158,11,.45);color:#fcd34d}.an-pill.alert{background:rgba(239,68,68,.2);border:1px solid rgba(239,68,68,.5);color:#fca5a5}.med-status-patient{flex:1;min-width:0;display:flex;align-items:center;gap:8px;padding:5px 12px 5px 6px;border-radius:999px;background:rgba(255,255,255,.1);border:1px solid rgba(255,255,255,.18)}.med-chip-icon{width:26px;height:26px;border-radius:8px;background:#3b82f6;display:grid;place-items:center;font-size:12px;flex-shrink:0}#dashPatientName{font-size:.78rem;font-weight:800;color:#fff;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;min-width:0}.session-bar{flex-shrink:0;display:flex;align-items:center;gap:12px;padding:9px 14px}.session-info{display:flex;align-items:center;gap:10px;flex:1;min-width:0}.session-dot{width:11px;height:11px;border-radius:50%;background:#cbd5e1;flex-shrink:0}.session-dot.on{background:#ef4444;animation:statusPulse 1.2s infinite}.session-info strong{display:block;font-size:.88rem}.session-info span{display:block;font-size:.72rem;color:var(--muted);font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.session-timer{font-size:1.25rem;font-weight:800;font-variant-numeric:tabular-nums;color:#1e3a8a;min-width:64px;text-align:center}.dash-section-label{flex-shrink:0;font-size:.66rem;font-weight:800;text-transform:uppercase;letter-spacing:.1em;color:#94a3b8;padding:0 2px}.med-vitals-grid{flex-shrink:0;display:grid;grid-template-columns:1.15fr 1.15fr .85fr;gap:10px}.med-vital{display:flex;align-items:center;gap:14px;padding:14px 18px;border-radius:16px;min-height:104px;box-shadow:none!important}.med-vital-heart{background:#fff1f2;border:1.5px solid #fecdd3}.med-vital-spo2{background:#eff6ff;border:1.5px solid #bfdbfe}.med-vital-icon-wrap{flex-shrink:0;width:56px;display:flex;align-items:center;justify-content:center}.vital-icon-box{width:52px;height:52px;border-radius:14px;display:grid;place-items:center}.vital-icon-heart{background:#e11d48;color:#fff}.vital-icon-heart.beating{animation:heartbeat var(--beat-dur,.85s) ease-in-out infinite}@keyframes heartbeat{0%,100%{transform:scale(1)}14%{transform:scale(1.07)}28%{transform:scale(1)}42%{transform:scale(1.04)}56%{transform:scale(1)}}.vital-icon-heart svg{width:26px;height:26px;fill:currentColor}.vital-icon-spo2{background:#2563eb;color:#fff;animation:o2 3s ease-in-out infinite}@keyframes o2{0%,100%{transform:scale(1)}50%{transform:scale(1.06)}}.spo2-symbol{font-size:1rem;font-weight:800}.med-vital-body{flex:1;min-width:0}.med-vital-top{display:flex;justify-content:space-between;align-items:center;margin-bottom:5px;gap:6px}.med-vital-title{font-size:.7rem;font-weight:700;text-transform:uppercase;letter-spacing:.08em;color:#64748b}.med-vital-value{font-size:2rem;font-weight:800;letter-spacing:-.04em;line-height:1;margin-bottom:4px;font-variant-numeric:tabular-nums}.med-vital-heart .med-vital-value{color:#9f1239}.med-vital-spo2 .med-vital-value{color:#1e40af}#bpm.bpm-pulse{animation:bpmGlow .55s ease}@keyframes bpmGlow{0%,100%{opacity:1;filter:none}40%{opacity:.82;filter:brightness(1.15)}}.vital-flash{animation:vitalSoft .45s ease}@keyframes vitalSoft{0%,100%{opacity:1}50%{opacity:.75}}.med-unit{font-size:.75rem;font-weight:700;color:#94a3b8;margin-left:3px}.med-range{font-size:.65rem;font-weight:600;color:#94a3b8;margin-bottom:7px}.med-bar{height:5px;border-radius:999px;background:rgba(15,23,42,.06);overflow:hidden}.bar-fill{height:100%;border-radius:inherit;transition:width .55s cubic-bezier(.4,0,.2,1)}.med-vital-heart .bar-fill{background:#f43f5e}.med-vital-spo2 .bar-fill{background:#3b82f6}.med-vitals-side{display:flex;flex-direction:column;gap:7px}.med-vital-compact{flex:1;display:flex;align-items:center;gap:12px;padding:9px 14px;border-radius:14px;box-shadow:none!important}.med-vital-compact.temp{background:#fff7ed;border:1.5px solid #fed7aa}.med-vital-compact.room{background:#f0fdf4;border:1.5px solid #bbf7d0}.med-vital-compact.hum{background:#ecfeff;border:1.5px solid #a5f3fc}.med-compact-icon{width:36px;height:36px;flex-shrink:0;border-radius:11px;display:grid;place-items:center;color:#fff}.temp .med-compact-icon{background:#ea580c}.room .med-compact-icon{background:#16a34a}.hum .med-compact-icon{background:#0891b2}.med-compact-icon svg{width:19px;height:19px;stroke:currentColor;fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}.med-compact-body{flex:1;min-width:0}.med-compact-body .med-vital-title{font-size:.62rem}.med-compact-value{font-size:1.2rem;font-weight:800;letter-spacing:-.03em;line-height:1.1;font-variant-numeric:tabular-nums}.temp .med-compact-value{color:#c2410c}.room .med-compact-value{color:#15803d}.hum .med-compact-value{color:#0e7490}.med-compact-body .med-unit{font-size:.65rem}.med-compact-body .med-bar{height:4px;margin-top:5px}.temp .bar-fill{background:#f97316}.room .bar-fill{background:#22c55e}.hum .bar-fill{background:#06b6d4}.med-ecg{flex:1 1 auto;min-height:130px;display:flex;flex-direction:column;padding:10px 14px 12px;background:#f0fdf4;border:1.5px solid #bbf7d0;box-shadow:none!important}.ecg-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:7px;gap:10px;flex-shrink:0}.ecg-title-block{display:flex;align-items:center;gap:10px}.ecg-icon-wrap{width:32px;height:32px;border-radius:10px;background:#16a34a;display:grid;place-items:center;color:#fff}.ecg-icon-wrap svg{width:17px;height:17px;stroke:currentColor;fill:none;stroke-width:2.2;stroke-linecap:round;stroke-linejoin:round}.ecg-title-block h3{font-size:.9rem;letter-spacing:-.02em}.ecg-badge-pill{font-size:.62rem;font-weight:900;padding:5px 12px;border-radius:999px;letter-spacing:.06em;text-transform:uppercase;background:var(--blue-soft);color:var(--blue)}.ecg-badge-pill.good{background:var(--green-soft);color:var(--green)}.ecg-badge-pill.watch{background:var(--orange-soft);color:#b45309}.ecg-badge-pill.bad{background:var(--red-soft);color:var(--red)}.ecg-stage{flex:1;min-height:0;border-radius:14px;overflow:hidden;position:relative;background:linear-gradient(rgba(103,232,249,.06) 1px,transparent 1px),linear-gradient(90deg,rgba(103,232,249,.06) 1px,transparent 1px),linear-gradient(180deg,#06101d,#0f172a 62%,#08111f);background-size:24px 24px;border:1px solid rgba(15,23,42,.1)}.ecg-stage canvas{position:absolute;inset:0;width:100%;height:100%;display:block}.ecg-overlay-labels{position:absolute;top:8px;left:10px;z-index:2;display:flex;gap:12px;font-size:.62rem;font-weight:800;color:rgba(103,232,249,.55);letter-spacing:.06em;text-transform:uppercase;pointer-events:none}.guest-card{padding:26px 24px;text-align:center;max-width:560px;margin:10px auto}.guest-card .big{font-size:2.2rem;margin-bottom:8px}.guest-card h2{font-size:1.3rem;margin-bottom:8px}.guest-card p{font-size:.88rem;color:var(--muted);font-weight:600;line-height:1.5;margin-bottom:16px}.guest-card .row{display:flex;gap:10px;justify-content:center;flex-wrap:wrap}.record-banner{position:relative;overflow:hidden;border-radius:18px;margin-bottom:10px;background:linear-gradient(120deg,#1e3a8a,#2563eb 45%,#0891b2)}.record-profile{display:flex;align-items:center;gap:14px;padding:16px 18px;color:#fff;flex-wrap:wrap}.patient-avatar{width:68px;height:68px;border-radius:16px;font-size:1.4rem;font-weight:900;display:grid;place-items:center;background:linear-gradient(145deg,#60a5fa,#22d3ee);box-shadow:0 8px 20px rgba(0,0,0,.2);border:3px solid rgba(255,255,255,.7);flex-shrink:0}.record-profile-main{flex:1;min-width:180px}.record-profile-main h2{font-size:1.4rem;font-weight:900;letter-spacing:-.03em;margin-bottom:8px;word-break:break-word}.patient-chips{display:flex;flex-wrap:wrap;gap:6px}.patient-chip{font-size:.76rem;font-weight:800;padding:5px 11px;border-radius:999px;background:rgba(255,255,255,.18);border:1px solid rgba(255,255,255,.35);color:#fff;word-break:break-all}.record-actions{display:flex;gap:8px;flex-wrap:wrap}.btn-glow{background:#fff!important;color:#1d4ed8!important;box-shadow:0 6px 20px rgba(15,23,42,.25)}.btn-ghost{background:rgba(255,255,255,.18)!important;color:#fff!important;border:1px solid rgba(255,255,255,.4)!important}.record-section-title{font-size:.72rem;font-weight:900;text-transform:uppercase;letter-spacing:.08em;color:var(--muted);margin:10px 0 8px 2px}.record-stats-row{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}.record-stat{padding:14px 10px;border-radius:14px;text-align:center;display:flex;flex-direction:column;align-items:center;gap:6px}.record-stat-icon{width:40px;height:40px;border-radius:12px;display:grid;place-items:center;font-size:18px}.rc-age{background:linear-gradient(180deg,#eff6ff,#fff);border:1px solid #bfdbfe}.rc-age .record-stat-icon{background:#dbeafe}.rc-gender{background:linear-gradient(180deg,#fdf2f8,#fff);border:1px solid #fbcfe8}.rc-gender .record-stat-icon{background:#fce7f3}.rc-blood{background:linear-gradient(180deg,#fef2f2,#fff);border:1px solid #fecaca}.rc-blood .record-stat-icon{background:#fee2e2}.record-stat-label,.record-detail-label{font-size:.65rem;font-weight:800;text-transform:uppercase;letter-spacing:.06em;color:var(--muted)}.record-stat-value{font-size:1.05rem;font-weight:900;word-break:break-word}.record-contact-row{display:grid;grid-template-columns:1fr 1fr;gap:8px}.record-detail-card{padding:14px 16px;border-radius:14px;display:flex;align-items:center;gap:12px;min-width:0}.rc-phone{background:linear-gradient(135deg,#ecfdf5,#fff);border:1px solid #bbf7d0}.rc-mail{background:linear-gradient(135deg,#f5f3ff,#fff);border:1px solid #ddd6fe}.field-icon{width:34px;height:34px;border-radius:10px;display:grid;place-items:center;font-size:15px;flex-shrink:0;background:#e2e8f0}.record-detail-value{font-size:.92rem;font-weight:800;margin-top:2px;word-break:break-all}.record-note{margin-top:10px;padding:14px 16px;border-radius:14px;background:linear-gradient(180deg,#fffbeb,#fff);border:1px solid #fde68a;font-size:.88rem;font-weight:600;color:#475569;line-height:1.5}.modal{display:none;position:fixed;inset:0;z-index:200;align-items:center;justify-content:center;padding:16px}.modal.open{display:flex}.modal-backdrop{position:absolute;inset:0;background:rgba(15,23,42,.5)}.modal-card{position:relative;z-index:1;width:min(580px,100%);max-height:min(92vh,720px);overflow-y:auto;padding:18px 20px 20px}.modal-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px;padding-bottom:10px;border-bottom:1px solid #e2e8f0}.modal-head h3{font-size:1rem;margin:0}.btn-icon{width:32px;height:32px;border-radius:10px;border:1px solid #e2e8f0;background:#fff;color:var(--muted);font-size:1.1rem;cursor:pointer;display:grid;place-items:center}.tabs{display:flex;gap:6px;margin-bottom:12px;background:#f1f5f9;padding:4px;border-radius:12px}.tabs button{flex:1;border:none;background:transparent;padding:8px;border-radius:9px;font-weight:800;font-size:.82rem;cursor:pointer;font-family:inherit;color:var(--muted)}.tabs button.active{background:#fff;color:var(--blue);box-shadow:0 2px 8px rgba(15,23,42,.1)}.form-grid{display:grid;grid-template-columns:1fr 1fr;gap:9px}.form-field{display:flex;flex-direction:column;gap:4px}.form-field.full{grid-column:span 2}.form-field label{font-size:.68rem;color:var(--muted);font-weight:800;text-transform:uppercase;letter-spacing:.06em}.form-field input,.form-field select{padding:9px 11px;border-radius:10px;border:1px solid #e2e8f0;background:#fff;font-size:.88rem;font-weight:600;color:var(--text);font-family:inherit;width:100%}.form-field input:focus,.form-field select:focus{outline:none;border-color:var(--blue);box-shadow:0 0 0 3px rgba(37,99,235,.12)}.form-actions{display:flex;gap:8px;margin-top:14px;flex-wrap:wrap;align-items:center}.form-msg{font-size:.8rem;font-weight:800;margin-top:10px;min-height:1.2em;color:var(--red)}.form-msg.ok{color:var(--green)}.link-btn{background:none;border:none;color:var(--blue);font-weight:800;font-size:.8rem;cursor:pointer;font-family:inherit;padding:0}.sum-table{width:100%;border-collapse:collapse;font-size:.84rem;margin:6px 0 12px}.sum-table th{background:#f1f5f9;text-align:left;padding:8px 10px;font-size:.68rem;text-transform:uppercase;letter-spacing:.05em;color:#475569}.sum-table td{padding:8px 10px;border-bottom:1px solid #f1f5f9;font-weight:700}.sum-note{font-size:.84rem;font-weight:700;padding:10px 12px;border-radius:10px;margin-bottom:8px;line-height:1.45}.sum-note.ok{background:var(--green-soft);color:#15803d}.sum-note.warn{background:var(--orange-soft);color:#b45309}.sum-note.bad{background:var(--red-soft);color:#b91c1c}.sum-note.info{background:var(--blue-soft);color:#1d4ed8}.toast{position:fixed;left:50%;bottom:22px;transform:translateX(-50%) translateY(30px);background:#0f172a;color:#fff;padding:11px 18px;border-radius:12px;font-size:.84rem;font-weight:700;opacity:0;pointer-events:none;transition:all .25s;z-index:300;max-width:90vw;text-align:center}.toast.show{opacity:1;transform:translateX(-50%) translateY(0)}.toast.bad{background:#b91c1c}.toast.ok{background:#15803d}.hist-top{display:flex;justify-content:space-between;align-items:center;gap:12px;padding:12px 16px;margin-bottom:10px;flex-wrap:wrap}.hist-top h3{font-size:1rem}.hist-top span.note{display:block;font-size:.74rem;color:var(--muted);font-weight:600;margin-top:2px}.seg{display:flex;background:#f1f5f9;padding:3px;border-radius:10px}.seg button{border:none;background:transparent;padding:7px 16px;border-radius:8px;font-weight:800;font-size:.8rem;cursor:pointer;font-family:inherit;color:var(--muted)}.seg button.active{background:#fff;color:var(--blue);box-shadow:0 2px 6px rgba(15,23,42,.12)}.hist-empty{padding:30px 20px;text-align:center;font-weight:700;color:var(--muted);line-height:1.6}.hist-cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(130px,1fr));gap:8px;margin-bottom:10px}.hist-card{padding:12px 14px}.hist-card .l{font-size:.64rem;font-weight:800;text-transform:uppercase;letter-spacing:.06em;color:var(--muted)}.hist-card .v{font-size:1.25rem;font-weight:900;margin-top:3px;font-variant-numeric:tabular-nums}.hist-card .d{font-size:.7rem;font-weight:800;margin-top:2px}.d.up{color:#b45309}.d.down{color:#2563eb}.d.same{color:#64748b}.chart-grid{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-bottom:10px}.chart-card{padding:12px 14px}.chart-card h4{font-size:.8rem;margin-bottom:8px}.chart-box{position:relative;height:210px}.hist-table-wrap{overflow-x:auto;padding:4px 6px 8px}.logging-toolbar{padding:12px 16px;display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;margin-bottom:10px}.logging-controls{display:flex;align-items:center;gap:10px;flex-wrap:wrap}.logging-controls label{font-size:.72rem;font-weight:900;text-transform:uppercase;letter-spacing:.06em;color:var(--muted)}.logging-controls select{padding:9px 12px;border-radius:10px;border:1px solid #e2e8f0;background:#fff;font-size:.85rem;font-weight:700;font-family:inherit}.btn-log{padding:9px 14px;font-size:.78rem}.logging-stats{display:flex;align-items:center;gap:14px;font-size:.78rem;font-weight:800;color:var(--muted)}.log-status-pill{padding:5px 12px;border-radius:999px;font-size:.68rem;font-weight:900;letter-spacing:.05em;text-transform:uppercase}.log-status-pill.stopped{background:#f1f5f9;color:#64748b}.log-status-pill.running{background:#dcfce7;color:#16a34a}.logging-table-wrap{border-radius:16px;overflow:hidden}.logging-table-head{padding:12px 16px;border-bottom:1px solid #e2e8f0;display:flex;justify-content:space-between;align-items:center}.logging-table-head h4{font-size:.85rem;font-weight:900}.logging-table-scroll{max-height:55vh;overflow:auto}.log-table{width:100%;border-collapse:collapse;font-size:.78rem}.log-table th{position:sticky;top:0;background:#f1f5f9;padding:10px 12px;text-align:left;font-weight:900;color:#475569;text-transform:uppercase;letter-spacing:.05em;font-size:.68rem;border-bottom:2px solid #e2e8f0}.log-table td{padding:9px 12px;border-bottom:1px solid #f1f5f9;font-weight:600}.log-table tbody tr:nth-child(even){background:#fafbfc}.log-empty{padding:40px!important;text-align:center;color:var(--muted);font-weight:700}.alerts-hero{padding:14px 16px;display:flex;justify-content:space-between;align-items:center;gap:12px;border-radius:16px;background:linear-gradient(120deg,#7f1d1d,#dc2626 40%,#ea580c);color:#fff;box-shadow:0 8px 28px rgba(220,38,38,.25);margin-bottom:10px}.alerts-hero h3{font-size:1.05rem;font-weight:900;margin:0 0 3px;color:#fff}.alerts-hero p{font-size:.72rem;color:rgba(255,255,255,.85);margin:0;font-weight:600}.alerts-status-badge{font-size:.68rem;font-weight:900;padding:8px 14px;border-radius:999px;letter-spacing:.06em;text-transform:uppercase;flex-shrink:0;background:rgba(255,255,255,.95)}.alerts-status-badge.good{color:#16a34a}.alerts-status-badge.watch{color:#b45309}.alerts-status-badge.bad{color:#ef4444}.alerts-summary{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-bottom:10px}.alerts-summary-card{padding:10px 12px;border-radius:12px;text-align:center;font-size:.65rem;font-weight:800;text-transform:uppercase;letter-spacing:.05em}.alerts-summary-card span{display:block;font-size:1.35rem;font-weight:900;margin-bottom:2px}.alerts-summary-card.warn{background:#fff7ed;border:1px solid #fdba74;color:#c2410c}.alerts-summary-card.ok{background:#f0fdf4;border:1px solid #86efac;color:#15803d}.alerts-summary-card.info{background:#eff6ff;border:1px solid #93c5fd;color:#1d4ed8}.alerts-section{margin-bottom:12px}.alerts-section-title{font-size:.7rem;font-weight:900;text-transform:uppercase;letter-spacing:.08em;color:var(--muted);margin:0 0 8px 2px}.alert-row{display:flex;gap:12px;align-items:flex-start;padding:12px 14px;border-radius:14px;margin-bottom:8px;border:1px solid #e8eef5;background:#fff}.alert-row.alert-ok{border-left:4px solid #22c55e;background:linear-gradient(90deg,#f0fdf4,#fff)}.alert-row.alert-warn{border-left:4px solid #f59e0b;background:linear-gradient(90deg,#fffbeb,#fff)}.alert-row.alert-bad{border-left:4px solid #ef4444;background:linear-gradient(90deg,#fef2f2,#fff)}.alert-row.alert-info{border-left:4px solid #3b82f6;background:linear-gradient(90deg,#eff6ff,#fff)}.alert-row-icon{width:42px;height:42px;flex-shrink:0;border-radius:12px;display:grid;place-items:center;font-size:20px;background:#dbeafe}.alert-ok .alert-row-icon{background:#dcfce7}.alert-warn .alert-row-icon{background:#fef3c7}.alert-bad .alert-row-icon{background:#fee2e2}.alert-row-body{flex:1;min-width:0}.alert-row-top{display:flex;align-items:flex-start;justify-content:space-between;gap:8px;margin-bottom:4px}.alert-row-top strong{font-size:.88rem}.alert-pill{flex-shrink:0;font-size:.58rem;font-weight:900;padding:3px 8px;border-radius:999px;letter-spacing:.05em;text-transform:uppercase}.alert-pill.ok{background:#dcfce7;color:#16a34a}.alert-pill.warn{background:#fef3c7;color:#b45309}.alert-pill.bad{background:#fee2e2;color:#ef4444}.alert-pill.info{background:#dbeafe;color:#2563eb}.alert-row-body>p{font-size:.78rem;color:#475569;line-height:1.4;margin:0 0 6px;font-weight:600}.alert-tip{font-size:.72rem!important;color:#64748b!important;padding:7px 10px;background:rgba(255,255,255,.7);border-radius:8px;border:1px dashed #cbd5e1;margin:0!important}.alert-tip:empty{display:none}.alerts-suggestions{padding:14px 16px;border-radius:14px;background:linear-gradient(135deg,#eff6ff,#f0fdf4);border:1px solid #bfdbfe}.alert-suggest-list{list-style:none;margin:0;padding:0;display:flex;flex-direction:column;gap:8px}.alert-suggest-list li{font-size:.78rem;font-weight:600;color:#334155;line-height:1.45;padding:9px 12px;background:#fff;border-radius:10px;border:1px solid #e2e8f0}@media (max-width:1024px){.med-vitals-grid{grid-template-columns:1fr 1fr}.med-vitals-side{grid-column:span 2;flex-direction:row}.med-vital-compact{flex:1;min-width:0}}@media (max-width:768px){body{align-items:stretch;justify-content:stretch}.viewport-wrap{width:100vw;width:100dvw;height:100vh;height:100dvh;max-width:none;max-height:none;aspect-ratio:auto}.app-shell{flex-direction:column}.main{flex:1;min-height:0;order:1}.sidebar{order:2;width:100%;flex-shrink:0;padding:0;border-right:none;border-top:1px solid rgba(255,255,255,.1)}.sidebar-brand,.nav-label{display:none}.sidebar-foot{display:flex;align-items:center;justify-content:space-between;padding:6px 14px;border-top:none;border-bottom:1px solid rgba(255,255,255,.08)}.nav{flex-direction:row;flex:none;gap:2px;padding:4px 6px;padding-bottom:max(6px,env(safe-area-inset-bottom))}.nav-item{flex:1;flex-direction:column;align-items:center;justify-content:center;gap:3px;padding:8px 2px;min-height:54px;font-size:.58rem;text-align:center;border-radius:10px}.nav-text-long{display:none}.nav-text-short{display:inline}.topbar{padding:8px 12px;gap:8px}.topbar h1{font-size:1rem}.topbar p{display:none}.topbar-meta{display:none}.acc-chip{max-width:120px}.page,#page-dashboard.page.active{padding:8px 10px 12px;overflow-y:auto}.med-dash{min-height:min-content}.med-status-bar{flex-wrap:wrap}.an-pill{flex:1 1 100%}.med-status-patient{flex:1 1 100%}.session-bar{flex-wrap:wrap}.session-info{flex:1 1 100%}.session-bar .btn{flex:1}.med-vitals-grid{grid-template-columns:1fr}.med-vitals-side{grid-column:auto;flex-direction:column}.med-vital{min-height:auto;padding:12px 14px}.med-ecg{flex:none;min-height:0}.ecg-stage{flex:none;height:210px}.record-stats-row,.record-contact-row,.chart-grid{grid-template-columns:1fr}.form-grid{grid-template-columns:1fr}.form-field.full{grid-column:span 1}.modal{align-items:flex-end;padding:8px}.modal-card{border-radius:18px 18px 0 0}.logging-toolbar{flex-direction:column;align-items:stretch}.logging-controls{flex-direction:column;align-items:stretch}.log-table{min-width:520px}}</style> </head> <body> <div class="viewport-wrap"><div class="app-shell"> <aside class="sidebar"> <div class="sidebar-brand"> <div class="sidebar-logo"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M4 12h2l2-4 3 8 2-5 2 5 3-8 2 4h2"/></svg></div> <div><strong>VitalKit</strong><span>Patient Care IoT</span></div> </div> <div class="nav-label">Clinical</div> <nav class="nav"> <button class="nav-item active" data-page="dashboard"><span class="nav-icon-wrap">&#128147;</span><span><span class="nav-text-long">Vitals Monitor</span><span class="nav-text-short">Vitals</span></span></button> <button class="nav-item" data-page="patient"><span class="nav-icon-wrap">&#128100;</span><span><span class="nav-text-long">Patient Record</span><span class="nav-text-short">Patient</span></span></button> <button class="nav-item" data-page="history"><span class="nav-icon-wrap">&#128200;</span><span><span class="nav-text-long">My History</span><span class="nav-text-short">History</span></span></button> <button class="nav-item" data-page="logging"><span class="nav-icon-wrap">&#128202;</span><span><span class="nav-text-long">Data Logging</span><span class="nav-text-short">Logging</span></span></button> <button class="nav-item" data-page="alerts"><span class="nav-icon-wrap">&#128680;</span><span><span class="nav-text-long">Alerts</span><span class="nav-text-short">Alerts</span></span></button> </nav> <div class="sidebar-foot"> <div class="live-pill"><span class="live-dot" id="liveDot"></span><span id="connText">Connecting</span></div> <span id="clock">--:--:--</span> </div> </aside> <div class="main"> <header class="topbar"> <div><h1 id="pageTitle">Vitals Monitor</h1><p id="pageSubtitle">Real-time cardiac and physiological monitoring</p></div> <div class="topbar-actions"> <button type="button" class="sound-toggle" id="btnSoundToggle" title="Toggle heartbeat sound" aria-label="Toggle heartbeat sound"> <svg class="sound-on" viewBox="0 0 24 24"><path d="M11 5L6 9H2v6h4l5 4V5z"/><path d="M15.54 8.46a5 5 0 0 1 0 7.07"/><path d="M19.07 4.93a10 10 0 0 1 0 14.14"/></svg> <svg class="sound-off" viewBox="0 0 24 24"><path d="M11 5L6 9H2v6h4l5 4V5z"/><line x1="23" y1="9" x2="17" y2="15"/><line x1="17" y1="9" x2="23" y2="15"/></svg> </button> <button type="button" class="acc-chip" id="accChip"><span class="av" id="accAv">G</span><span class="nm" id="accName">Guest</span></button> <div class="topbar-meta"><span>Last update</span><strong id="lastUpdate">--</strong></div> </div> </header> <div class="page-area"> <!-- VITALS --> <section class="page active" id="page-dashboard"> <div class="med-dash"> <div class="med-status-bar"> <div class="med-status-pill live-pill-dash"><span class="med-status-dot"></span><span>Live</span></div> <div class="med-status-pill an-pill idle" id="anPill"><span class="an-dot"></span><span id="anText">IDLE</span></div> <div class="med-status-patient"><span class="med-chip-icon">&#128100;</span><span id="dashPatientName">Guest</span></div> </div> <div class="session-bar glass"> <div class="session-info"> <span class="session-dot" id="sessDot"></span> <div><strong id="sessTitle">No active session</strong><span id="sessSub">Start a session to record min / max / average and save it to your history</span></div> </div> <div class="session-timer" id="sessTimer">00:00</div> <button class="btn btn-green" id="btnSessStart">&#9654; Start Session</button> <button class="btn btn-red hidden" id="btnSessEnd">&#9632; End Session</button> </div> <div class="dash-section-label">Live Vitals</div> <div class="med-vitals-grid"> <div class="med-vital med-vital-heart glass"> <div class="med-vital-icon-wrap"><div class="vital-icon-box vital-icon-heart" id="heartIcon"> <svg viewBox="0 0 24 24"><path d="M12 21.35l-1.45-1.32C5.4 15.36 2 12.28 2 8.5 2 5.42 4.42 3 7.5 3c1.74 0 3.41.81 4.5 2.09C13.09 3.81 14.76 3 16.5 3 19.58 3 22 5.42 22 8.5c0 3.78-3.4 6.86-8.55 11.54L12 21.35z"/></svg> </div></div> <div class="med-vital-body"> <div class="med-vital-top"><span class="med-vital-title">Heart Rate <small id="hrSrcTag" style="text-transform:none;letter-spacing:0;font-weight:700;color:#94a3b8"></small></span><span class="badge watch" id="bpmBadge">WAIT</span></div> <div class="med-vital-value" id="bpmWrap"><span id="bpm">--</span><span class="med-unit">BPM</span></div> <div class="med-range">Normal range: 60 &ndash; 100 BPM</div> <div class="med-bar"><div class="bar-fill" id="bpmBar" style="width:6%"></div></div> </div> </div> <div class="med-vital med-vital-spo2 glass"> <div class="med-vital-icon-wrap"><div class="vital-icon-box vital-icon-spo2"><span class="spo2-symbol">O&#8322;</span></div></div> <div class="med-vital-body"> <div class="med-vital-top"><span class="med-vital-title">Blood Oxygen</span><span class="badge watch" id="spo2Badge">WAIT</span></div> <div class="med-vital-value" id="spo2Wrap"><span id="spo2">--</span><span class="med-unit">% SpO&#8322;</span></div> <div class="med-range">Normal range: 95 &ndash; 100%</div> <div class="med-bar"><div class="bar-fill" id="spo2Bar" style="width:6%"></div></div> </div> </div> <div class="med-vitals-side"> <div class="med-vital-compact glass temp"> <div class="med-compact-icon"><svg viewBox="0 0 24 24"><path d="M14 14.76V3.5a2.5 2.5 0 0 0-5 0v11.26a4.5 4.5 0 1 0 5 0z"/></svg></div> <div class="med-compact-body"> <div class="med-vital-top"><span class="med-vital-title">Body Temp</span><span class="badge watch" id="tempBadge">WAIT</span></div> <div class="med-compact-value" id="bodyTempWrap"><span id="bodyTemp">--</span><span class="med-unit">&deg;C</span></div> <div class="med-bar"><div class="bar-fill" id="bodyTempBar" style="width:6%"></div></div> </div> </div> <div class="med-vital-compact glass room"> <div class="med-compact-icon"><svg viewBox="0 0 24 24"><path d="M3 10.5L12 3l9 7.5V20a1 1 0 0 1-1 1h-5v-6H9v6H4a1 1 0 0 1-1-1v-9.5z"/></svg></div> <div class="med-compact-body"> <div class="med-vital-top"><span class="med-vital-title">Room Temp</span><span class="badge watch" id="roomBadge">WAIT</span></div> <div class="med-compact-value" id="roomTempWrap"><span id="roomTemp">--</span><span class="med-unit">&deg;C</span></div> <div class="med-bar"><div class="bar-fill" id="roomTempBar" style="width:6%"></div></div> </div> </div> <div class="med-vital-compact glass hum"> <div class="med-compact-icon"><svg viewBox="0 0 24 24"><path d="M12 2.69l5.66 5.66a8 8 0 1 1-11.31 0z"/></svg></div> <div class="med-compact-body"> <div class="med-vital-top"><span class="med-vital-title">Humidity</span><span class="badge watch" id="humBadge">WAIT</span></div> <div class="med-compact-value" id="humidityWrap"><span id="humidity">--</span><span class="med-unit">% RH</span></div> <div class="med-bar"><div class="bar-fill" id="humBar" style="width:6%"></div></div> </div> </div> </div> </div> <div class="dash-section-label">ECG Waveform</div> <div class="glass med-ecg"> <div class="ecg-head"> <div class="ecg-title-block"> <div class="ecg-icon-wrap"><svg viewBox="0 0 24 24"><path d="M4 12h2l2-4 3 8 2-5 2 5 3-8 2 4h2"/></svg></div> <h3>Electrocardiogram &middot; Lead I</h3> </div> <span class="ecg-badge-pill live" id="ecgBadge">STREAMING</span> </div> <div class="ecg-stage"> <div class="ecg-overlay-labels"><span>1 mV/div</span><span>25 mm/s</span></div> <canvas id="ecgCanvas"></canvas> </div> </div> </div> </section> <!-- PATIENT RECORD --> <section class="page" id="page-patient"> <div class="guest-card glass" id="guestCard"> <div class="big">&#128075;</div> <h2>You are in guest mode</h2> <p>Live vitals and sessions work without an account. Log in (or create an account) to save each session and see your earlier readings as graphs.</p> <div class="row"> <button class="btn btn-primary" id="btnGuestLogin">Log in</button> <button class="btn btn-secondary" id="btnGuestSignup">Create account</button> </div> <div class="form-msg" id="fbStateMsg" style="text-align:center"></div> </div> <div id="profileView" class="hidden"> <div class="record-banner glass"> <div class="record-profile"> <div class="patient-avatar" id="viewAvatar">?</div> <div class="record-profile-main"> <h2 id="viewName">--</h2> <div class="patient-chips"><span class="patient-chip" id="viewEmailChip">--</span></div> </div> <div class="record-actions"> <button class="btn btn-glow" id="btnEditProfile">&#9998; Edit</button> <button class="btn btn-ghost" id="btnLogout">Log out</button> </div> </div> </div> <h4 class="record-section-title">Personal Information</h4> <div class="record-stats-row"> <div class="record-stat glass rc-age"><span class="record-stat-icon">&#127874;</span><span class="record-stat-label">Age</span><span class="record-stat-value" id="viewAge">--</span></div> <div class="record-stat glass rc-gender"><span class="record-stat-icon">&#9895;</span><span class="record-stat-label">Gender</span><span class="record-stat-value" id="viewGender">--</span></div> <div class="record-stat glass rc-blood"><span class="record-stat-icon">&#128167;</span><span class="record-stat-label">Blood</span><span class="record-stat-value" id="viewBlood">--</span></div> </div> <h4 class="record-section-title">Contact</h4> <div class="record-contact-row"> <div class="record-detail-card glass rc-phone"><span class="field-icon">&#128222;</span><div><div class="record-detail-label">Phone</div><div class="record-detail-value" id="viewPhone">--</div></div></div> <div class="record-detail-card glass rc-mail"><span class="field-icon">&#9993;</span><div><div class="record-detail-label">Email</div><div class="record-detail-value" id="viewEmail">--</div></div></div> </div> <div class="record-note" id="recordNote">Loading your records...</div> </div> </section> <!-- HISTORY --> <section class="page" id="page-history"> <div class="hist-top glass"> <div><h3>My History</h3><span class="note" id="histNote">Log in to see your earlier readings</span></div> <div class="seg hidden" id="histMode"><button data-mode="daily" class="active">Daily</button><button data-mode="monthly">Monthly</button></div> </div> <div class="hist-empty glass" id="histGuest">You are in guest mode. Log in or create an account to save sessions and see your earlier readings here.<br><br><button class="btn btn-primary" id="btnHistLogin">Log in / Sign up</button></div> <div class="hist-empty glass hidden" id="histEmpty">No records yet. Run a session on the Vitals page &mdash; when you end it, it is saved here.</div> <div id="histBody" class="hidden"> <div class="hist-cards" id="histCards"></div> <div class="chart-grid"> <div class="chart-card glass"><h4>&#10084; Heart rate (BPM)</h4><div class="chart-box"><canvas id="chHr"></canvas></div></div> <div class="chart-card glass"><h4>O&#8322; Blood oxygen (%)</h4><div class="chart-box"><canvas id="chSpo2"></canvas></div></div> <div class="chart-card glass"><h4>&#127777; Body temperature (&deg;C)</h4><div class="chart-box"><canvas id="chTemp"></canvas></div></div> <div class="chart-card glass"><h4>&#128680; Session status</h4><div class="chart-box"><canvas id="chStatus"></canvas></div></div> </div> <div class="chart-card glass hist-table-wrap"><h4 style="padding:8px 8px 0">Details</h4><div id="histTable"></div></div> <div class="form-msg" id="chartMsg"></div> </div> </section> <!-- DATA LOGGING --> <section class="page" id="page-logging"> <div class="logging-toolbar glass"> <div class="logging-controls"> <label for="logInterval">Interval</label> <select id="logInterval"><option value="2000">2 seconds</option><option value="3000">3 seconds</option><option value="5000" selected>5 seconds</option><option value="10000">10 seconds</option><option value="30000">30 seconds</option><option value="60000">60 seconds</option></select> <button type="button" class="btn btn-log btn-green" id="btnLogStart">&#9654; Start</button> <button type="button" class="btn btn-log btn-red" id="btnLogStop">&#9632; Stop</button> <button type="button" class="btn btn-log btn-secondary" id="btnLogClear">Clear</button> <button type="button" class="btn btn-log btn-primary" id="btnLogExport">&#128196; Export Excel</button> </div> <div class="logging-stats"><span id="logCount">0 records</span><span class="log-status-pill stopped" id="logStatus">Stopped</span></div> </div> <div class="logging-table-wrap glass"> <div class="logging-table-head"><h4>&#128202; Vitals Data Log (saved in this browser only)</h4><span style="font-size:.72rem;color:var(--muted);font-weight:700" id="logIntervalLabel">Every 5s</span></div> <div class="logging-table-scroll"> <table class="log-table"><thead><tr><th>#</th><th>Timestamp</th><th>BPM</th><th>SpO&#8322; (%)</th><th>Body Temp (&deg;C)</th><th>Room Temp (&deg;C)</th><th>Humidity (%)</th></tr></thead> <tbody id="logTableBody"><tr><td colspan="7" class="log-empty">No data logged yet. Press Start to begin recording.</td></tr></tbody></table> </div> </div> </section> <!-- ALERTS --> <section class="page" id="page-alerts"> <div class="alerts-hero"> <div><h3>&#128680; Clinical Alert Center</h3><p>Live sensor status, smart analysis &amp; care suggestions</p></div> <span class="alerts-status-badge good" id="alertBadge">SAFE</span> </div> <div class="alerts-summary"> <div class="alerts-summary-card warn glass"><span id="alertWarnCount">0</span>Warnings</div> <div class="alerts-summary-card ok glass"><span id="alertOkCount">0</span>Normal</div> <div class="alerts-summary-card info glass"><span id="alertInfoCount">0</span>Info</div> </div> <div id="alertSections"></div> <div class="alerts-suggestions glass"> <h4 class="alerts-section-title" style="color:#1d4ed8">&#128161; Suggestions</h4> <ul class="alert-suggest-list" id="alertSuggestions"><li>Suggestions will appear as data arrives.</li></ul> </div> <p style="font-size:.7rem;color:var(--muted);font-weight:600;margin-top:10px;text-align:center">Screening prototype for learning &mdash; not a medical device. Always consult a doctor.</p> </section> </div> </div> </div></div> <!-- LOGIN / SIGN UP --> <div class="modal" id="authModal"> <div class="modal-backdrop" data-close="authModal"></div> <div class="modal-card glass"> <div class="modal-head"><h3 id="authTitle">Log in</h3><button type="button" class="btn-icon" data-close="authModal">&times;</button></div> <div class="tabs"><button type="button" id="tabLogin" class="active">Log in</button><button type="button" id="tabSignup">Create account</button></div> <div class="form-grid"> <div class="form-field full hidden" data-signup><label for="auName">Full name</label><input type="text" id="auName" autocomplete="name" placeholder="e.g. Asha Patil" /></div> <div class="form-field full"><label for="auEmail">Email</label><input type="email" id="auEmail" autocomplete="email" placeholder="you@example.com" /></div> <div class="form-field"><label for="auPw">Password</label><input type="password" id="auPw" autocomplete="current-password" placeholder="min 6 characters" /></div> <div class="form-field hidden" data-signup><label for="auPw2">Confirm password</label><input type="password" id="auPw2" autocomplete="new-password" /></div> <div class="form-field hidden" data-signup><label for="auDob">Date of birth</label><input type="date" id="auDob" /></div> <div class="form-field hidden" data-signup><label for="auBlood">Blood group</label> <select id="auBlood"><option value="">Select</option><option>A+</option><option>A-</option><option>B+</option><option>B-</option><option>AB+</option><option>AB-</option><option>O+</option><option>O-</option></select></div> <div class="form-field hidden" data-signup><label for="auGender">Gender</label> <select id="auGender"><option value="">Select</option><option>Male</option><option>Female</option><option>Other</option></select></div> <div class="form-field hidden" data-signup><label for="auPhone">Phone</label><input type="tel" id="auPhone" autocomplete="tel" placeholder="10-digit mobile number" /></div> </div> <div class="form-actions"> <button type="button" class="btn btn-primary" id="btnAuthSubmit">Log in</button> <button type="button" class="btn btn-secondary" data-close="authModal">Cancel</button> <button type="button" class="link-btn" id="btnForgot">Forgot password?</button> </div> <div class="form-msg" id="authMsg"></div> </div> </div> <!-- EDIT PROFILE --> <div class="modal" id="profileModal"> <div class="modal-backdrop" data-close="profileModal"></div> <div class="modal-card glass"> <div class="modal-head"><h3>Edit details</h3><button type="button" class="btn-icon" data-close="profileModal">&times;</button></div> <div class="form-grid"> <div class="form-field"><label for="pfName">Full name</label><input type="text" id="pfName" /></div> <div class="form-field"><label for="pfDob">Date of birth</label><input type="date" id="pfDob" /></div> <div class="form-field"><label for="pfBlood">Blood group</label> <select id="pfBlood"><option value="">Select</option><option>A+</option><option>A-</option><option>B+</option><option>B-</option><option>AB+</option><option>AB-</option><option>O+</option><option>O-</option></select></div> <div class="form-field"><label for="pfGender">Gender</label> <select id="pfGender"><option value="">Select</option><option>Male</option><option>Female</option><option>Other</option></select></div> <div class="form-field full"><label for="pfPhone">Phone</label><input type="tel" id="pfPhone" /></div> </div> <div class="form-actions"><button type="button" class="btn btn-primary" id="btnSaveProfile">Save changes</button><button type="button" class="btn btn-secondary" data-close="profileModal">Cancel</button></div> <div class="form-msg" id="pfMsg"></div> </div> </div> <!-- SESSION SUMMARY --> <div class="modal" id="summaryModal"> <div class="modal-backdrop" data-close="summaryModal"></div> <div class="modal-card glass"> <div class="modal-head"><h3>Session summary</h3><button type="button" class="btn-icon" data-close="summaryModal">&times;</button></div> <div id="sumBody"></div> <div class="form-actions" id="sumActions"></div> </div> </div> <div class="toast" id="toast"></div>
<script>
const $ = (id) => document.getElementById(id);
const pad = (n) => String(n).padStart(2, "0");
const pages = {
  dashboard: ["Vitals Monitor", "Real-time cardiac and physiological monitoring"],
  patient: ["Patient Record", "Your account and personal details"],
  history: ["My History", "Earlier sessions by date or month"],
  logging: ["Data Logging", "Record vitals at selected intervals and export"],
  alerts: ["Clinical Alerts", "Warnings, smart analysis and sensor status"]
};
/* ------------------------------------------------------------------ state */
const S = {
  user: null, profile: null, sessions: [], sessionsLoaded: false,
  pending: null, fbOk: false, fbMsg: "Connecting to cloud...",
  authTab: "login", histMode: "daily", gapDays: null, summaryShown: null
};
try { const p = sessionStorage.getItem("vk_pending"); if (p) S.pending = JSON.parse(p); } catch (e) {}
function toast(msg, kind) {
  const t = $("toast");
  t.textContent = msg;
  t.className = "toast show " + (kind || "");
  clearTimeout(toast._t);
  toast._t = setTimeout(() => t.classList.remove("show"), 3800);
}
async function fetchJson(url, ms) {
  const ac = new AbortController();
  const to = setTimeout(() => ac.abort(), ms || 4000);
  try {
    const r = await fetch(url, { cache: "no-store", signal: ac.signal });
    if (!r.ok) throw new Error("HTTP " + r.status);
    return await r.json();
  } finally { clearTimeout(to); }
}
function fmtTime() { return new Date().toLocaleTimeString([], { hour: "2-digit", minute: "2-digit", second: "2-digit" }); }
function fmtDate(ts) { return new Date(ts).toLocaleDateString([], { day: "2-digit", month: "short", year: "numeric" }); }
function calcAge(dob) {
  if (!dob) return null;
  const b = new Date(dob), n = new Date();
  if (isNaN(b.getTime())) return null;
  let a = n.getFullYear() - b.getFullYear();
  const m = n.getMonth() - b.getMonth();
  if (m < 0 || (m === 0 && n.getDate() < b.getDate())) a--;
  return a;
}
function initials(name) {
  const p = (name || "").trim().split(/\s+/).filter(Boolean);
  if (!p.length) return "?";
  if (p.length === 1) return p[0].slice(0, 2).toUpperCase();
  return (p[0][0] + p[p.length - 1][0]).toUpperCase();
}
function esc(s) { return String(s == null ? "" : s).replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c])); }
/* ------------------------------------------------------------ navigation */
document.querySelectorAll(".nav-item").forEach((btn) => {
  btn.addEventListener("click", () => showPage(btn.dataset.page));
});
function showPage(id) {
  document.querySelectorAll(".nav-item").forEach((b) => b.classList.toggle("active", b.dataset.page === id));
  document.querySelectorAll(".page").forEach((p) => p.classList.remove("active"));
  $("page-" + id).classList.add("active");
  $("pageTitle").textContent = pages[id][0];
  $("pageSubtitle").textContent = pages[id][1];
  $("btnSoundToggle").style.display = id === "dashboard" ? "" : "none";
  if (id === "dashboard") requestAnimationFrame(resizeCanvas);
  if (id === "history") renderHistory();
  $("page-" + id).scrollTop = 0;
}
$("accChip").addEventListener("click", () => showPage("patient"));
document.querySelectorAll("[data-close]").forEach((el) => el.addEventListener("click", () => $(el.dataset.close).classList.remove("open")));
document.addEventListener("keydown", (e) => { if (e.key === "Escape") document.querySelectorAll(".modal.open").forEach((m) => m.classList.remove("open")); });
/* ------------------------------------------------------------ connection */
let connOnline = false, connFailStreak = 0;
const CONN_FAIL_LIMIT = 12;
function setConn(ok) {
  if (connOnline === ok) return;
  connOnline = ok;
  $("connText").textContent = ok ? "Live" : "Offline";
  $("liveDot").className = ok ? "live-dot" : "live-dot off";
  if (!ok) { $("anPill").className = "med-status-pill an-pill idle"; $("anText").textContent = "OFFLINE \u00B7 device not reachable"; }
}
function markConnSuccess() { connFailStreak = 0; setConn(true); }
function markConnFailure() { connFailStreak++; if (connFailStreak >= CONN_FAIL_LIMIT) setConn(false); }
function touchUpdate() { $("lastUpdate").textContent = "Just now"; $("clock").textContent = fmtTime(); }
function setBadge(el, text, kind) {
  el.textContent = text;
  if (el.id === "alertBadge") el.className = "alerts-status-badge " + kind;
  else if (el.id === "ecgBadge") el.className = "ecg-badge-pill " + kind;
  else el.className = "badge " + kind;
}
function setBar(el, pct) { el.style.width = Math.max(6, Math.min(pct, 100)) + "%"; }
function flashVital(el) { if (!el) return; el.classList.remove("vital-flash"); void el.offsetWidth; el.classList.add("vital-flash"); }
/* ------------------------------------------------------------------- ECG */
const PLOT_MAX = 1023, ECG_POLL_MS = 25, BPM_UI_MS = 1000, ECG_Y_MARGIN = 24, SCROLL_STEP = 1;
const canvas = $("ecgCanvas"), ctx = canvas.getContext("2d");
let canvasW = 0, canvasH = 0, heightOld = 0, traceReady = false, ecgPollBusy = false;
let leadsOffState = true, hrSrc = 0, prevSrc = 0, latestBpm = 0, displayedBpm = -1, lastBpmUiTick = 0, lastBeatAnimBpm = 0, bpmUiReady = false, prevLeadsOff = true;
let lastVitals = { spo2: -1, finger: false, spo2Valid: false, bodyT: -999, roomT: 0, hum: 0, bme: false };
let A = { st: 3, why: "", trend: "", ctx: "", sess: 0, sec: 0, phase: 0, cal: 0, bHr: 0, bSp: 0, bT: 0, sim: 0 };
function resizeCanvas() {
  const stage = canvas.parentElement;
  if (!stage) return;
  const w = stage.clientWidth, h = stage.clientHeight;
  if (w < 10 || h < 10 || (w === canvasW && h === canvasH)) return;
  canvasW = w; canvasH = h; canvas.width = w; canvas.height = h;
  ctx.setTransform(1, 0, 0, 1, 0, 0); ctx.clearRect(0, 0, w, h);
  heightOld = h * 0.54; traceReady = false;
}
if (window.ResizeObserver) new ResizeObserver(resizeCanvas).observe(canvas.parentElement);
window.addEventListener("resize", resizeCanvas);
window.addEventListener("orientationchange", () => setTimeout(resizeCanvas, 200));
requestAnimationFrame(() => requestAnimationFrame(resizeCanvas));
function valueToY(v, h, lo) {
  if (lo) return h * 0.54;
  const plotH = h - ECG_Y_MARGIN * 2;
  const c = Math.max(0, Math.min(PLOT_MAX, v));
  return ECG_Y_MARGIN + plotH * (1 - c / PLOT_MAX);
}
function drawEcgPoint(v, lo) {
  const w = canvasW, h = canvasH;
  if (w < 8 || h < 8) return;
  const y = valueToY(v, h, lo);
  if (traceReady) {
    const img = ctx.getImageData(SCROLL_STEP, 0, w - SCROLL_STEP, h);
    ctx.putImageData(img, 0, 0);
    ctx.clearRect(w - SCROLL_STEP, 0, SCROLL_STEP, h);
  } else { traceReady = true; heightOld = y; }
  ctx.beginPath();
  ctx.moveTo(Math.max(0, w - SCROLL_STEP - 1), heightOld);
  ctx.lineTo(w - 1, y);
  ctx.strokeStyle = lo ? "#67e8f9" : "#16a34a";
  ctx.lineWidth = 2.2; ctx.lineJoin = "round"; ctx.lineCap = "round";
  ctx.stroke();
  heightOld = y;
}
/* ----------------------------------------------------- heart sound / beat */
let heartAudioCtx = null, heartSoundOn = true, heartSoundTimer = null, lastSoundBpm = 0, audioUnlocked = false;
function getAudio() { if (!heartAudioCtx) heartAudioCtx = new (window.AudioContext || window.webkitAudioContext)(); return heartAudioCtx; }
async function unlockHeartAudio() {
  try {
    const c = getAudio();
    if (c.state === "suspended") await c.resume();
    audioUnlocked = true;
    if (heartSoundOn && latestBpm > 0) startHeartSound(latestBpm);
  } catch (e) {}
}
function playMonitorBeep() {
  if (!heartSoundOn || !audioUnlocked) return;
  try {
    const c = getAudio(), t = c.currentTime;
    const master = c.createGain(); master.gain.setValueAtTime(0.14, t); master.connect(c.destination);
    const o1 = c.createOscillator(), g1 = c.createGain();
    o1.type = "sine"; o1.frequency.setValueAtTime(920, t); o1.frequency.exponentialRampToValueAtTime(720, t + 0.05);
    g1.gain.setValueAtTime(0, t); g1.gain.linearRampToValueAtTime(1, t + 0.006); g1.gain.exponentialRampToValueAtTime(0.001, t + 0.065);
    o1.connect(g1); g1.connect(master); o1.start(t); o1.stop(t + 0.07);
    const o2 = c.createOscillator(), g2 = c.createGain();
    o2.type = "sine"; o2.frequency.setValueAtTime(580, t + 0.09);
    g2.gain.setValueAtTime(0, t + 0.09); g2.gain.linearRampToValueAtTime(0.55, t + 0.1); g2.gain.exponentialRampToValueAtTime(0.001, t + 0.17);
    o2.connect(g2); g2.connect(master); o2.start(t + 0.09); o2.stop(t + 0.18);
  } catch (e) {}
}
function stopHeartSound() { if (heartSoundTimer) { clearInterval(heartSoundTimer); heartSoundTimer = null; } lastSoundBpm = 0; }
function startHeartSound(bpm) {
  if (!bpm || bpm <= 0 || !heartSoundOn) { stopHeartSound(); return; }
  if (heartSoundTimer && lastSoundBpm === bpm) return;
  stopHeartSound();
  lastSoundBpm = bpm;
  if (audioUnlocked) playMonitorBeep();
  heartSoundTimer = setInterval(() => { if (audioUnlocked) playMonitorBeep(); }, 60000 / bpm);
}
function syncSoundBtn() {
  const b = $("btnSoundToggle");
  b.classList.toggle("muted", !heartSoundOn);
  b.title = heartSoundOn ? "Mute heartbeat sound" : "Enable heartbeat sound";
}
syncSoundBtn();
["click", "touchstart"].forEach((ev) => document.addEventListener(ev, () => unlockHeartAudio(), { once: true, passive: true, capture: true }));
$("btnSoundToggle").addEventListener("click", async (e) => {
  e.stopPropagation();
  await unlockHeartAudio();
  heartSoundOn = !heartSoundOn;
  syncSoundBtn();
  if (heartSoundOn) { if (latestBpm > 0) startHeartSound(latestBpm); } else stopHeartSound();
});
function setHeartBeatAnim(bpm) {
  const el = $("heartIcon");
  const active = bpm > 0;
  if (!active) { el.classList.remove("beating"); lastBeatAnimBpm = 0; stopHeartSound(); return; }
  if (!el.classList.contains("beating")) el.classList.add("beating");
  if (lastBeatAnimBpm !== bpm) { lastBeatAnimBpm = bpm; el.style.setProperty("--beat-dur", (60 / bpm) + "s"); }
  startHeartSound(bpm);
}
function applyBpmUi(bpm) {
  displayedBpm = bpm;
  $("hrSrcTag").textContent = bpm > 0 ? (hrSrc === 2 ? "\u00B7 finger sensor" : "\u00B7 ECG") : "";
  const el = $("bpm");
  if (bpm > 0) {
    const changed = el.textContent !== String(bpm);
    el.textContent = bpm;
    if (changed) { el.classList.remove("bpm-pulse"); void el.offsetWidth; el.classList.add("bpm-pulse"); }
    setBar($("bpmBar"), bpm);
    const ok = bpm >= 60 && bpm <= 100;
    setBadge($("bpmBadge"), ok ? "NORMAL" : "CHECK", ok ? "good" : "watch");
    setHeartBeatAnim(bpm);
  } else {
    el.textContent = "--"; setBar($("bpmBar"), 6); setBadge($("bpmBadge"), "WAIT", "watch"); setHeartBeatAnim(0);
  }
}
function maybeUpdateBpmUi(bpm) {
  latestBpm = bpm;
  const now = Date.now();
  const changed = prevLeadsOff !== leadsOffState || prevSrc !== hrSrc;
  prevLeadsOff = leadsOffState;
  prevSrc = hrSrc;
  if (bpm <= 0 || changed) { lastBpmUiTick = now; bpmUiReady = false; applyBpmUi(bpm); return; }
  if (!bpmUiReady || now - lastBpmUiTick >= BPM_UI_MS) { lastBpmUiTick = now; bpmUiReady = true; applyBpmUi(bpm); }
}
/* -------------------------------------------------------------- vitals UI */
function updateSpo2Ui(spo2, finger, valid) {
  if (finger && valid && spo2 > 0) {
    $("spo2").textContent = spo2; flashVital($("spo2Wrap")); setBar($("spo2Bar"), spo2);
    setBadge($("spo2Badge"), spo2 >= 95 ? "NORMAL" : "LOW", spo2 >= 95 ? "good" : "watch");
  } else { $("spo2").textContent = "--"; setBar($("spo2Bar"), 6); setBadge($("spo2Badge"), "WAIT", "watch"); }
}
function updateBodyUi(t) {
  if (t > -100) {
    $("bodyTemp").textContent = t.toFixed(1); flashVital($("bodyTempWrap")); setBar($("bodyTempBar"), t * 2);
    const ok = t >= 36.1 && t <= 37.2;
    setBadge($("tempBadge"), ok ? "NORMAL" : "CHECK", ok ? "good" : "watch");
  } else { $("bodyTemp").textContent = "--"; setBar($("bodyTempBar"), 6); setBadge($("tempBadge"), "WAIT", "watch"); }
}
function updateRoomUi(rt, hum, ok) {
  if (ok) {
    $("roomTemp").textContent = rt.toFixed(1); $("humidity").textContent = hum.toFixed(1);
    flashVital($("roomTempWrap")); flashVital($("humidityWrap"));
    setBar($("roomTempBar"), Math.min(rt * 3, 100)); setBar($("humBar"), hum);
    setBadge($("roomBadge"), "NORMAL", "good"); setBadge($("humBadge"), "NORMAL", "good");
  } else {
    $("roomTemp").textContent = "--"; $("humidity").textContent = "--";
    setBar($("roomTempBar"), 6); setBar($("humBar"), 6);
    setBadge($("roomBadge"), "WAIT", "watch"); setBadge($("humBadge"), "WAIT", "watch");
  }
}
/* --------------------------------------------------------- analysis banner */
const ST = [["NORMAL", "normal"], ["MONITOR", "monitor"], ["ALERT", "alert"], ["IDLE", "idle"]];
function updateAnalysisUi() {
  const i = Math.min(3, Math.max(0, A.st));
  $("anPill").className = "med-status-pill an-pill " + ST[i][1];
  $("anText").textContent = ST[i][0] + " \u00B7 " + A.why;
}
/* ------------------------------------------------------------- alerts page */
const ALERT_LAYOUT = [
  ["&#10084; Cardiac Monitoring", [1, 2]],
  ["&#128167; Oxygen &amp; Respiratory", [3]],
  ["&#127777; Temperature &amp; Environment", [4, 5]],
  ["&#129504; Smart Analysis", [7, 8, 9]],
  ["&#128225; System Status", [6]]
];
function buildAlerts() {
  $("alertSections").innerHTML = ALERT_LAYOUT.map(([title, rows]) =>
    '<div class="alerts-section"><h4 class="alerts-section-title">' + title + "</h4>" +
    rows.map((n) => '<div class="alert-row alert-info glass" id="alertRow' + n + '"><div class="alert-row-icon" id="alertIcon' + n + '">&#8505;</div><div class="alert-row-body"><div class="alert-row-top"><strong id="alertTitle' + n + '">Waiting...</strong><span class="alert-pill info" id="alertPill' + n + '">INFO</span></div><p id="alertMsg' + n + '">Waiting for data...</p><p class="alert-tip" id="alertTip' + n + '"></p></div></div>').join("") +
    "</div>").join("");
}
function setAlertRow(n, c) {
  $("alertTitle" + n).textContent = c.title;
  $("alertMsg" + n).textContent = c.msg;
  $("alertTip" + n).textContent = c.tip || "";
  $("alertIcon" + n).textContent = c.icon;
  $("alertPill" + n).textContent = c.pill;
  $("alertPill" + n).className = "alert-pill " + c.state;
  $("alertRow" + n).className = "alert-row alert-" + c.state + " glass";
  return c.state;
}
function updateAlerts() {
  const v = lastVitals, bpm = displayedBpm > 0 ? displayedBpm : (latestBpm > 0 ? latestBpm : -1);
  let warn = 0, ok = 0, info = 0;
  const sug = [];
  const count = (s) => { if (s === "ok") ok++; else if (s === "warn" || s === "bad") warn++; else info++; };
  const via = hrSrc === 2 ? " (finger sensor)" : "";
  if (bpm > 100) {
    count(setAlertRow(1, { title: "Elevated Heart Rate", msg: bpm + " BPM" + via + " \u2014 above normal resting range.", tip: "Make sure the patient is resting. Recheck in 5 minutes.", icon: "\u2764", pill: "CHECK", state: "warn" }));
    sug.push("Heart rate is high \u2014 confirm the patient is resting.");
  } else if (bpm > 0 && bpm < 60) {
    count(setAlertRow(1, { title: "Low Heart Rate", msg: bpm + " BPM" + via + " \u2014 below normal resting range.", tip: "Check sensor contact. See a clinician if it persists.", icon: "\u2764", pill: "CHECK", state: "warn" }));
    sug.push("Low heart rate \u2014 verify sensor contact and patient status.");
  } else if (bpm > 0) {
    count(setAlertRow(1, { title: "Heart Rate Normal", msg: bpm + " BPM" + via + " \u2014 within healthy resting range.", tip: "Continue routine monitoring.", icon: "\u2705", pill: "NORMAL", state: "ok" }));
  } else if (leadsOffState) {
    count(setAlertRow(1, { title: "No Heart Rate Yet", msg: "ECG leads are off and no finger is on the pulse sensor.", tip: "Place a finger on the MAX30102 sensor (or attach ECG electrodes).", icon: "\u23F3", pill: "WAIT", state: "info" }));
  } else {
    count(setAlertRow(1, { title: "Detecting Heartbeat", msg: "Leads connected. Waiting for a stable BPM.", tip: "Keep the patient still.", icon: "\u23F3", pill: "WAIT", state: "info" }));
  }
  if (leadsOffState) count(setAlertRow(2, { title: "ECG Not Connected", msg: "No ECG waveform \u2014 electrodes are off (optional).", tip: "ECG is optional: heart rate also works from the finger sensor. Use an ECG simulator for bench tests.", icon: "\u26A1", pill: "OFF", state: "info" }));
  else count(setAlertRow(2, { title: "ECG Streaming Live", msg: "PQRST waveform updating in real time.", tip: "Report unusual spikes to a clinician.", icon: "\u26A1", pill: "LIVE", state: "ok" }));
  const sp = v.spo2;
  if (!v.finger) {
    count(setAlertRow(3, { title: "SpO\u2082 \u2014 No Finger", msg: "Place a finger on the MAX30102 sensor.", tip: "Remove nail polish; warm cold fingers.", icon: "O\u2082", pill: "WAIT", state: "info" }));
    sug.push("Place a finger on the SpO\u2082 sensor with light, steady pressure.");
  } else if (sp > 0 && sp < 90 && v.spo2Valid) {
    count(setAlertRow(3, { title: "Critical Low SpO\u2082", msg: sp + "% \u2014 critically low.", tip: "Seek immediate clinical attention.", icon: "\u26A0", pill: "CRITICAL", state: "bad" }));
    sug.push("URGENT: SpO\u2082 critically low \u2014 get clinical help.");
  } else if (sp > 0 && sp < 95 && v.spo2Valid) {
    count(setAlertRow(3, { title: "Low SpO\u2082", msg: sp + "% \u2014 below 95%.", tip: "Reposition the finger; keep it warm and still.", icon: "O\u2082", pill: "CHECK", state: "warn" }));
    sug.push("SpO\u2082 below 95% \u2014 reposition the finger and recheck.");
  } else if (sp > 0 && v.spo2Valid) {
    count(setAlertRow(3, { title: "SpO\u2082 Normal", msg: sp + "% \u2014 within healthy range.", tip: "Keep steady finger contact.", icon: "\u2705", pill: "NORMAL", state: "ok" }));
  } else {
    count(setAlertRow(3, { title: "Calculating SpO\u2082", msg: "Finger detected. Reading is stabilising...", tip: "Hold still for 10\u201315 seconds.", icon: "O\u2082", pill: "WAIT", state: "info" }));
  }
  const bt = v.bodyT;
  if (bt > 37.5) {
    count(setAlertRow(4, { title: "Elevated Body Temperature", msg: bt.toFixed(1) + " \u00B0C \u2014 above normal.", tip: "Monitor for other symptoms.", icon: "\uD83C\uDF21", pill: "CHECK", state: "warn" }));
    sug.push("Body temperature is high \u2014 monitor closely.");
  } else if (bt > 0 && bt < 35.5) {
    count(setAlertRow(4, { title: "Low Body Temperature", msg: bt.toFixed(1) + " \u00B0C \u2014 below normal.", tip: "Check probe contact; keep the patient warm.", icon: "\uD83C\uDF21", pill: "CHECK", state: "warn" }));
  } else if (bt > -100) {
    count(setAlertRow(4, { title: "Body Temperature Normal", msg: bt.toFixed(1) + " \u00B0C \u2014 within normal range.", tip: "Reading stable.", icon: "\u2705", pill: "NORMAL", state: "ok" }));
  } else {
    count(setAlertRow(4, { title: "Body Temp \u2014 Waiting", msg: "DS18B20 temperature probe initialising...", tip: "Check the DS18B20 data line on GPIO 4 and its 4.7 kΩ pull-up.", icon: "\uD83C\uDF21", pill: "WAIT", state: "info" }));
  }
  if (v.bme) {
    let s = "ok", pill = "NORMAL", t = "Room Environment Normal";
    let msg = "Room " + v.roomT.toFixed(1) + " \u00B0C \u00B7 Humidity " + v.hum.toFixed(1) + "%", tip = "Comfortable clinical range.";
    if (v.roomT > 28 || v.roomT < 18) { s = "warn"; pill = "CHECK"; t = "Room Temperature Alert"; msg = "Room " + v.roomT.toFixed(1) + " \u00B0C \u2014 outside 18\u201328 \u00B0C."; tip = "Adjust ventilation or cooling."; sug.push("Room temperature out of range \u2014 check ventilation."); }
    if (v.hum > 70 || v.hum < 30) { s = "warn"; pill = "CHECK"; t = "Humidity Alert"; msg = "Humidity " + v.hum.toFixed(1) + "% \u2014 outside 30\u201370%."; tip = "Use a humidifier or dehumidifier."; sug.push("Room humidity out of range."); }
    count(setAlertRow(5, { title: t, msg: msg, tip: tip, icon: "\uD83C\uDFE0", pill: pill, state: s }));
  } else {
    count(setAlertRow(5, { title: "BME280 Waiting", msg: "Room temperature / humidity sensor not ready.", tip: "Check BME280 wiring (SDA 21, SCL 22, 3.3V, GND).", icon: "\uD83C\uDFE0", pill: "WAIT", state: "info" }));
  }
  if (connOnline) count(setAlertRow(6, { title: "Monitor Connected", msg: "ESP32 live link active.", tip: "If readings freeze, refresh the page.", icon: "\uD83D\uDCF6", pill: "LIVE", state: "ok" }));
  else { count(setAlertRow(6, { title: "Monitor Offline", msg: "Lost connection to the ESP32.", tip: "Check ESP32 power and Wi-Fi / hotspot.", icon: "\u274C", pill: "OFFLINE", state: "bad" })); sug.push("Device offline \u2014 check power and Wi-Fi."); }
  // smart analysis rows
  if (!A.sess) count(setAlertRow(7, { title: "Personal Baseline", msg: "No baseline yet.", tip: "Start a session. Your first 2 minutes (or your earlier visits) become your baseline.", icon: "\uD83D\uDCCA", pill: "INFO", state: "info" }));
  else if (A.phase === 1) count(setAlertRow(7, { title: "Personal Baseline", msg: "Warming up sensors...", tip: "Keep leads, finger and probe in place.", icon: "\uD83D\uDCCA", pill: "WAIT", state: "info" }));
  else if (A.phase === 2) count(setAlertRow(7, { title: "Personal Baseline", msg: "Calibrating " + A.cal + "%", tip: "Stay relaxed and still for 2 minutes.", icon: "\uD83D\uDCCA", pill: "WAIT", state: "info" }));
  else if (A.bHr || A.bSp || A.bT) count(setAlertRow(7, { title: "Personal Baseline Ready", msg: "HR " + (A.bHr || "--") + " \u00B7 SpO\u2082 " + (A.bSp || "--") + " \u00B7 Temp " + (A.bT ? A.bT.toFixed(1) : "--"), tip: "Readings are compared with this baseline.", icon: "\u2705", pill: "READY", state: "ok" }));
  else count(setAlertRow(7, { title: "Baseline Unavailable", msg: "Not enough valid readings for a baseline.", tip: "Only the normal-range checks are used.", icon: "\uD83D\uDCCA", pill: "INFO", state: "info" }));
  const tr = A.trend || "";
  if (tr === "Stable") count(setAlertRow(8, { title: "Trend", msg: "Stable \u2014 no drift detected over the last minutes.", tip: "", icon: "\uD83D\uDCC8", pill: "STABLE", state: "ok" }));
  else if (/^(Collecting|Start)/.test(tr) || !tr) count(setAlertRow(8, { title: "Trend", msg: tr || "Waiting...", tip: "", icon: "\uD83D\uDCC8", pill: "INFO", state: "info" }));
  else { count(setAlertRow(8, { title: "Trend Warning", msg: tr, tip: "A slow drift can matter even when each reading looks normal.", icon: "\uD83D\uDCC9", pill: "CHECK", state: "warn" })); sug.push(tr + " \u2014 recheck the patient."); }
  const cx = A.ctx || "";
  if (/possible/.test(cx)) count(setAlertRow(9, { title: "Room vs Body", msg: cx, tip: "Body and room temperature are read together.", icon: "\uD83C\uDF21", pill: "CHECK", state: "warn" }));
  else if (/^Waiting/.test(cx) || !cx) count(setAlertRow(9, { title: "Room vs Body", msg: cx || "Waiting...", tip: "", icon: "\uD83C\uDF21", pill: "INFO", state: "info" }));
  else count(setAlertRow(9, { title: "Room vs Body", msg: cx, tip: "", icon: "\u2705", pill: "OK", state: "ok" }));
  if (A.st === 1 || A.st === 2) sug.unshift("Analysis: " + A.why + ".");
  $("alertWarnCount").textContent = warn; $("alertOkCount").textContent = ok; $("alertInfoCount").textContent = info;
  $("alertSuggestions").innerHTML = (sug.length ? sug : ["All readings look fine. Continue routine monitoring."]).map((s) => "<li>" + esc(s) + "</li>").join("");
  if (A.st === 2) setBadge($("alertBadge"), "ALERT", "bad");
  else if (A.st === 1 || warn > 0) setBadge($("alertBadge"), "CHECK", "watch");
  else setBadge($("alertBadge"), "SAFE", "good");
}
buildAlerts();
/* ------------------------------------------------------------ polling loops */
function drawEcgSamples(samples, lo) { for (let i = 0; i < samples.length; i++) drawEcgPoint(samples[i], lo); }
async function pollEcg() {
  if (ecgPollBusy) return;
  ecgPollBusy = true;
  try {
    const r = await fetch("/api/ecg", { cache: "no-store" });
    if (!r.ok) throw new Error("ecg");
    const d = await r.json();
    markConnSuccess(); touchUpdate();
    leadsOffState = !!d.lo;
    hrSrc = d.src || 0;
    if (!A.sess) {
      maybeUpdateBpmUi(-1);
      setBadge($("ecgBadge"), "START SESSION", "watch");
      // Do not render ECG samples until the user starts a monitoring session.
    } else {
      maybeUpdateBpmUi(d.bpm);
      setBadge($("ecgBadge"), d.lo ? "LEADS OFF" : "LIVE", d.lo ? "watch" : "live");
      drawEcgSamples(Array.isArray(d.v) ? d.v : [d.v], d.lo);
    }
  } catch (e) {
    markConnFailure();
    if (!connOnline) setBadge($("ecgBadge"), "ERROR", "bad");
  } finally { ecgPollBusy = false; }
}
let sessLocal = { on: false, sec: 0, at: 0 };
async function pollVitals() {
  try {
    const d = await fetchJson("/api/vitals", 3000);
    markConnSuccess(); touchUpdate();
    lastVitals = { spo2: d.spo2, finger: !!d.finger, spo2Valid: !!d.spo2Valid, bodyT: d.bodyT, roomT: d.roomT, hum: d.hum, bme: !!d.bme };
    A = { st: d.st, why: d.why, trend: d.trend, ctx: d.ctx, sess: d.sess, sec: d.sec, phase: d.phase, cal: d.cal, bHr: d.bHr, bSp: d.bSp, bT: d.bT, sim: d.sim };
    // Room environment is independent of a patient session; show it as soon as BME280 is ready.
    updateRoomUi(d.roomT, d.hum, lastVitals.bme);
    // Patient measurements are shown only during an explicitly started monitoring session.
    if (A.sess) {
      updateSpo2Ui(d.spo2, lastVitals.finger, lastVitals.spo2Valid);
      updateBodyUi(d.bodyT);
    } else {
      updateSpo2Ui(-1, false, false);
      updateBodyUi(-999);
    }
    updateAnalysisUi();
    updateSessionUi();
    updateAlerts();
  } catch (e) { markConnFailure(); }
}
setInterval(() => { $("clock").textContent = fmtTime(); }, 1000);
setInterval(pollEcg, ECG_POLL_MS);
setInterval(pollVitals, 1500);
/* ----------------------------------------------------------------- session */
function updateSessionUi() {
  const on = !!A.sess;
  sessLocal = { on: on, sec: A.sec, at: Date.now() };
  $("btnSessStart").classList.toggle("hidden", on);
  $("btnSessEnd").classList.toggle("hidden", !on);
  $("sessDot").className = "session-dot" + (on ? " on" : "");
  if (!on) {
    $("sessTitle").textContent = "No active session";
    $("sessSub").textContent = S.user ? "Start a session \u2014 it is saved to your history when you end it" : "Start a session to record min / max / average (log in to save it)";
    $("sessTimer").textContent = "00:00";
  } else if (A.phase === 1) { $("sessTitle").textContent = "Session running"; $("sessSub").textContent = "Warming up sensors \u2014 keep leads, finger and probe in place"; }
  else if (A.phase === 2) { $("sessTitle").textContent = "Session running"; $("sessSub").textContent = "Calibrating your personal baseline " + A.cal + "% \u2014 stay relaxed and still"; }
  else { $("sessTitle").textContent = "Monitoring"; $("sessSub").textContent = "Comparing readings with your baseline (HR " + (A.bHr || "--") + ", SpO\u2082 " + (A.bSp || "--") + ")"; }
}
setInterval(() => {
  if (!sessLocal.on) return;
  const s = Math.floor(sessLocal.sec + (Date.now() - sessLocal.at) / 1000);
  $("sessTimer").textContent = pad(Math.floor(s / 60)) + ":" + pad(s % 60);
}, 500);
function baselineFromHistory() {
  if (!S.user || !S.sessions.length) return null;
  const last = S.sessions.slice(-5);
  const f = (k) => { let s = 0, n = 0; last.forEach((x) => { const m = x[k]; if (m && m.n >= 10) { s += m.avg * m.n; n += m.n; } }); return n ? s / n : 0; };
  const hr = f("hr"), sp = f("spo2"), t = f("bodyTemp");
  if (!hr && !sp && !t) return null;
  return { hr: Math.round(hr), sp: Math.round(sp), t: t ? t.toFixed(1) : 0 };
}
$("btnSessStart").addEventListener("click", async () => {
  const b = baselineFromHistory();
  const q = b ? "?bhr=" + b.hr + "&bsp=" + b.sp + "&bt=" + b.t : "";
  try {
    await fetchJson("/api/session/start" + q);
    toast(b ? "Session started \u2014 using your earlier visits as baseline" : "Session started", "ok");
    pollVitals();
  } catch (e) { toast("Could not reach the device", "bad"); }
});
$("btnSessEnd").addEventListener("click", async () => {
  try {
    const sum = await fetchJson("/api/session/end", 6000);
    pollVitals();
    handleSummary(sum);
  } catch (e) { toast("Could not reach the device", "bad"); }
});
const SUM_ROWS = [["hr", "Heart rate", "BPM", 0], ["spo2", "SpO\u2082", "%", 0], ["bodyTemp", "Body temp", "\u00B0C", 1], ["roomTemp", "Room temp", "\u00B0C", 1], ["humidity", "Humidity", "%", 0]];
const ST_TXT = ["Normal", "Monitor", "Alert"];
function showSummary(sum, state) {
  S.summaryShown = sum;
  let h = "";
  if (!sum.ok) {
    h += '<div class="sum-note warn">' + esc(sum.err || "This session could not be recorded.") + "</div>";
    $("sumActions").innerHTML = '<button class="btn btn-secondary" data-close="summaryModal">Close</button>';
  } else {
    const m = Math.floor(sum.dur / 60), s = sum.dur % 60;
    h += '<p style="font-weight:700;margin-bottom:6px">Duration ' + m + " min " + s + " s &middot; Overall status: <b>" + ST_TXT[sum.worst] + "</b></p>";
    h += '<table class="sum-table"><thead><tr><th>Sensor</th><th>Min</th><th>Max</th><th>Avg</th><th>Readings</th></tr></thead><tbody>';
    SUM_ROWS.forEach(([k, label, unit, d]) => {
      const x = sum[k];
      if (x && x.n > 0) h += "<tr><td>" + label + " (" + unit + ")</td><td>" + x.min.toFixed(d) + "</td><td>" + x.max.toFixed(d) + "</td><td>" + x.avg.toFixed(d) + "</td><td>" + x.n + "</td></tr>";
      else h += "<tr><td>" + label + "</td><td colspan='4' style='color:#94a3b8'>no valid readings</td></tr>";
    });
    h += "</tbody></table>";
    let act = '<button class="btn btn-secondary" data-close="summaryModal">Close</button>';
    if (state === "saving") h += '<div class="sum-note info">Saving to your history...</div>';
    else if (state === "saved") h += '<div class="sum-note ok">Saved to your history &#10003;</div>';
    else if (state === "error") { h += '<div class="sum-note bad">Could not save (check internet / login). Your summary is kept \u2014 try again.</div>'; act = '<button class="btn btn-primary" id="btnRetrySave">Retry save</button>' + act; }
    else if (state === "login") { h += '<div class="sum-note info">You are a guest, so this was not saved. Log in or create an account and it will be saved automatically.</div>'; act = '<button class="btn btn-primary" id="btnSumLogin">Log in / Sign up</button>' + act; }
    $("sumActions").innerHTML = act;
  }
  $("sumBody").innerHTML = h;
  document.querySelectorAll("#sumActions [data-close]").forEach((el) => el.addEventListener("click", () => $(el.dataset.close).classList.remove("open")));
  const rt = $("btnRetrySave"); if (rt) rt.addEventListener("click", () => saveSummary(sum));
  const lg = $("btnSumLogin"); if (lg) lg.addEventListener("click", () => { $("summaryModal").classList.remove("open"); openAuth("login"); });
  $("summaryModal").classList.add("open");
}
function clean(m) { return m && m.n > 0 ? { min: +m.min.toFixed(1), max: +m.max.toFixed(1), avg: +m.avg.toFixed(1), n: m.n } : null; }
async function saveSummary(sum) {
  showSummary(sum, "saving");
  try {
    const p = { durationSec: sum.dur, status: sum.worst };
    ["hr", "spo2", "bodyTemp", "roomTemp", "humidity"].forEach((k) => { const c = clean(sum[k]); if (c) p[k] = c; });
    await FB.saveSession(S.user.uid, p);
    S.pending = null; try { sessionStorage.removeItem("vk_pending"); } catch (e) {}
    showSummary(sum, "saved");
    await reloadSessions();
  } catch (e) { S.pending = sum; showSummary(sum, "error"); }
}
async function handleSummary(sum) {
  if (!sum.ok) { showSummary(sum, "short"); return; }
  if (S.user) { await saveSummary(sum); }
  else { S.pending = sum; try { sessionStorage.setItem("vk_pending", JSON.stringify(sum)); } catch (e) {} showSummary(sum, "login"); }
}
async function reloadSessions() {
  if (!S.user) return;
  try { S.sessions = await FB.loadSessions(S.user.uid); S.sessionsLoaded = true; } catch (e) {}
  renderAccount(); renderHistory();
}
/* ------------------------------------------------------- account / login UI */
function renderAccount() {
  const logged = !!S.user;
  $("guestCard").classList.toggle("hidden", logged);
  $("profileView").classList.toggle("hidden", !logged);
  const name = logged ? ((S.profile && S.profile.name) || S.user.email) : "Guest";
  $("accName").textContent = logged ? name.split(" ")[0] : "Guest";
  $("accAv").textContent = logged ? initials(name) : "G";
  $("dashPatientName").textContent = logged ? name : "Guest (not logged in)";
  $("fbStateMsg").textContent = S.fbOk ? "" : S.fbMsg;
  if (!logged) return;
  const p = S.profile || {};
  const age = calcAge(p.dob);
  $("viewName").textContent = p.name || "(no name saved)";
  $("viewAvatar").textContent = initials(p.name || S.user.email);
  $("viewEmailChip").textContent = S.user.email;
  $("viewEmail").textContent = S.user.email;
  $("viewAge").textContent = age !== null ? age + " yrs" : "--";
  $("viewGender").textContent = p.gender || "--";
  $("viewBlood").textContent = p.bloodGroup || "--";
  $("viewPhone").textContent = p.phone || "--";
  if (!S.sessionsLoaded) $("recordNote").textContent = "Loading your records...";
  else if (!S.sessions.length) $("recordNote").textContent = "No earlier records exist yet. Run a session on the Vitals page \u2014 it will be saved here when you end it.";
  else { const last = S.sessions[S.sessions.length - 1]; $("recordNote").textContent = S.sessions.length + " saved session" + (S.sessions.length === 1 ? "" : "s") + ". Last visit: " + fmtDate(last.ts) + ". Open My History to see your graphs."; }
  updateSessionUi();
}
function openAuth(tab) {
  if (!S.fbOk) { toast(S.fbMsg, "bad"); return; }
  setAuthTab(tab || "login");
  $("authMsg").textContent = "";
  $("authModal").classList.add("open");
}
function setAuthTab(t) {
  S.authTab = t;
  $("tabLogin").classList.toggle("active", t === "login");
  $("tabSignup").classList.toggle("active", t === "signup");
  document.querySelectorAll("#authModal [data-signup]").forEach((el) => el.classList.toggle("hidden", t !== "signup"));
  $("btnAuthSubmit").textContent = t === "signup" ? "Create account" : "Log in";
  $("authTitle").textContent = t === "signup" ? "Create your account" : "Log in";
  $("btnForgot").classList.toggle("hidden", t !== "login");
  $("auPw").autocomplete = t === "signup" ? "new-password" : "current-password";
}
function friendlyErr(e) {
  const c = (e && e.code) || "";
  const map = {
    "auth/email-already-in-use": "This email already has an account \u2014 use Log in.",
    "auth/invalid-credential": "Wrong email or password.", "auth/wrong-password": "Wrong email or password.",
    "auth/user-not-found": "No account found for this email.", "auth/invalid-email": "That email address is not valid.",
    "auth/weak-password": "Password is too weak (use at least 6 characters).",
    "auth/network-request-failed": "No internet on this device \u2014 check your hotspot / Wi-Fi.",
    "auth/too-many-requests": "Too many attempts. Wait a minute and try again.",
    "PERMISSION_DENIED": "Database rules blocked this action (check your Firebase rules)."
  };
  if (map[c]) return map[c];
  if (e && /permission/i.test(e.message || "")) return map.PERMISSION_DENIED;
  return (e && (e.code || e.message)) || "Something went wrong.";
}
function readFields(pre) {
  return { name: $(pre + "Name").value.trim(), dob: $(pre + "Dob").value, bloodGroup: $(pre + "Blood").value, gender: $(pre + "Gender").value, phone: $(pre + "Phone").value.trim() };
}
function validateProfile(p) {
  if (p.name.length < 2) return "Enter your full name.";
  const a = calcAge(p.dob);
  if (!p.dob || a === null || a < 0 || a > 120) return "Enter a valid date of birth.";
  if (!p.bloodGroup) return "Select your blood group.";
  if (!p.gender) return "Select your gender.";
  if (p.phone.replace(/\D/g, "").length < 10) return "Enter a valid phone number (10 digits).";
  return "";
}
$("tabLogin").addEventListener("click", () => setAuthTab("login"));
$("tabSignup").addEventListener("click", () => setAuthTab("signup"));
$("btnGuestLogin").addEventListener("click", () => openAuth("login"));
$("btnGuestSignup").addEventListener("click", () => openAuth("signup"));
$("btnHistLogin").addEventListener("click", () => openAuth("login"));
$("btnAuthSubmit").addEventListener("click", async () => {
  const msg = $("authMsg"), email = $("auEmail").value.trim(), pw = $("auPw").value;
  msg.className = "form-msg"; msg.textContent = "";
  if (!email || pw.length < 6) { msg.textContent = "Enter your email and a password of at least 6 characters."; return; }
  const btn = $("btnAuthSubmit"); btn.disabled = true;
  try {
    if (S.authTab === "login") await FB.logIn(email, pw);
    else {
      const p = readFields("au");
      const err = validateProfile(p);
      if (err) { msg.textContent = err; return; }
      if (pw !== $("auPw2").value) { msg.textContent = "The two passwords do not match."; return; }
      await FB.signUp(email, pw, p);
    }
    $("authModal").classList.remove("open");
    ["auPw", "auPw2"].forEach((id) => { $(id).value = ""; });
    toast(S.authTab === "signup" ? "Account created \u2014 welcome!" : "Logged in", "ok");
  } catch (e) { msg.textContent = friendlyErr(e); }
  finally { btn.disabled = false; }
});
$("btnForgot").addEventListener("click", async () => {
  const email = $("auEmail").value.trim(), msg = $("authMsg");
  if (!email) { msg.className = "form-msg"; msg.textContent = "Type your email above first."; return; }
  try { await FB.reset(email); msg.className = "form-msg ok"; msg.textContent = "Password reset email sent \u2014 check your inbox."; }
  catch (e) { msg.className = "form-msg"; msg.textContent = friendlyErr(e); }
});
$("btnLogout").addEventListener("click", async () => { try { await FB.logOut(); toast("Logged out", "ok"); } catch (e) { toast(friendlyErr(e), "bad"); } });
$("btnEditProfile").addEventListener("click", () => {
  const p = S.profile || {};
  $("pfName").value = p.name || ""; $("pfDob").value = p.dob || ""; $("pfBlood").value = p.bloodGroup || ""; $("pfGender").value = p.gender || ""; $("pfPhone").value = p.phone || "";
  $("pfMsg").textContent = ""; $("profileModal").classList.add("open");
});
$("btnSaveProfile").addEventListener("click", async () => {
  const p = readFields("pf"), msg = $("pfMsg"), err = validateProfile(p);
  msg.className = "form-msg";
  if (err) { msg.textContent = err; return; }
  try {
    await FB.saveProfile(S.user.uid, p);
    S.profile = Object.assign({}, S.profile, p);
    renderAccount();
    $("profileModal").classList.remove("open");
    toast("Details saved", "ok");
  } catch (e) { msg.textContent = friendlyErr(e); }
});
/* called by the Firebase module whenever login state changes */
window.onFbAuth = async (user) => {
  S.user = user;
  if (!user) { S.profile = null; S.sessions = []; S.sessionsLoaded = false; S.gapDays = null; renderAccount(); renderHistory(); return; }
  try { S.profile = await FB.getProfile(user.uid); } catch (e) { S.profile = null; toast(friendlyErr(e), "bad"); }
  renderAccount();
  try { S.sessions = await FB.loadSessions(user.uid); S.sessionsLoaded = true; } catch (e) { S.sessions = []; S.sessionsLoaded = true; }
  const last = S.sessions[S.sessions.length - 1];
  S.gapDays = last ? (Date.now() - last.ts) / 86400000 : null;
  S.histMode = (S.gapDays === null || S.gapDays <= 30) ? "daily" : "monthly";
  if (S.pending) { await saveSummary(S.pending); }
  renderAccount(); renderHistory();
};
window.addEventListener("fb-state", () => {
  const st = window.FB_STATE || {};
  S.fbOk = !!st.ok; S.fbMsg = st.msg || "";
  renderAccount();
});
/* ----------------------------------------------------------------- history */
function groupSessions(list, mode) {
  const map = new Map();
  list.forEach((s) => {
    const d = new Date(s.ts);
    const key = d.getFullYear() + "-" + pad(d.getMonth() + 1) + (mode === "daily" ? "-" + pad(d.getDate()) : "");
    if (!map.has(key)) map.set(key, { key: key, date: d, items: [] });
    map.get(key).items.push(s);
  });
  const out = Array.from(map.values()).sort((a, b) => (a.key < b.key ? -1 : 1));
  out.forEach((g) => {
    g.label = mode === "daily" ? g.date.toLocaleDateString([], { day: "2-digit", month: "short" }) : g.date.toLocaleDateString([], { month: "short", year: "numeric" });
    g.visits = g.items.length;
    g.worst = Math.max.apply(null, g.items.map((x) => x.status || 0));
    g.counts = [0, 0, 0];
    g.items.forEach((x) => { g.counts[Math.min(2, x.status || 0)]++; });
    ["hr", "spo2", "bodyTemp", "roomTemp", "humidity"].forEach((k) => {
      let mn = Infinity, mx = -Infinity, sum = 0, n = 0;
      g.items.forEach((x) => { const m = x[k]; if (m && m.n > 0) { mn = Math.min(mn, m.min); mx = Math.max(mx, m.max); sum += m.avg * m.n; n += m.n; } });
      g[k] = n ? { min: mn, max: mx, avg: sum / n, n: n } : null;
    });
  });
  return out;
}
let charts = {}, chartLoading = null;
function loadChartJs() {
  if (window.Chart) return Promise.resolve();
  if (chartLoading) return chartLoading;
  chartLoading = new Promise((res, rej) => {
    const s = document.createElement("script");
    s.src = "https://cdn.jsdelivr.net/npm/chart.js@4.4.3/dist/chart.umd.min.js";
    s.onload = res; s.onerror = () => { chartLoading = null; rej(new Error("chart")); };
    document.head.appendChild(s);
  });
  return chartLoading;
}
function lineChart(id, labels, groups, key, color, yMin, yMax) {
  if (charts[id]) charts[id].destroy();
  const col = (f) => groups.map((g) => (g[key] ? +g[key][f].toFixed(1) : null));
  charts[id] = new Chart($(id), {
    type: "line",
    data: { labels: labels, datasets: [
      { label: "Min", data: col("min"), borderWidth: 0, pointRadius: 0, fill: false },
      { label: "Min\u2013Max range", data: col("max"), borderWidth: 0, pointRadius: 0, fill: "-1", backgroundColor: color + "33" },
      { label: "Average", data: col("avg"), borderColor: color, backgroundColor: color, borderWidth: 2.5, pointRadius: 4, tension: 0.25, fill: false }
    ] },
    options: { responsive: true, maintainAspectRatio: false, interaction: { mode: "index", intersect: false },
      plugins: { legend: { labels: { boxWidth: 12, filter: (i) => i.datasetIndex !== 0 } } },
      scales: { y: { suggestedMin: yMin, suggestedMax: yMax } } }
  });
}
function statusChart(labels, groups) {
  if (charts.chStatus) charts.chStatus.destroy();
  const cols = ["#22c55e", "#f59e0b", "#ef4444"], names = ["Normal", "Monitor", "Alert"];
  charts.chStatus = new Chart($("chStatus"), {
    type: "bar",
    data: { labels: labels, datasets: names.map((n, i) => ({ label: n, data: groups.map((g) => g.counts[i]), backgroundColor: cols[i] })) },
    options: { responsive: true, maintainAspectRatio: false, scales: { x: { stacked: true }, y: { stacked: true, ticks: { precision: 0 } } }, plugins: { legend: { labels: { boxWidth: 12 } } } }
  });
}
function renderHistory() {
  const logged = !!S.user, has = logged && S.sessions.length > 0;
  $("histGuest").classList.toggle("hidden", logged);
  $("histEmpty").classList.toggle("hidden", !(logged && S.sessionsLoaded && !has));
  $("histBody").classList.toggle("hidden", !has);
  $("histMode").classList.toggle("hidden", !has);
  if (!logged) { $("histNote").textContent = "Log in to see your earlier readings"; return; }
  if (!has) { $("histNote").textContent = S.sessionsLoaded ? "No records yet" : "Loading..."; return; }
  const DAY = 86400000, now = Date.now();
  let mode = S.histMode;
  let list = mode === "daily" ? S.sessions.filter((s) => now - s.ts <= 30 * DAY) : S.sessions.filter((s) => now - s.ts <= 366 * DAY);
  if (!list.length && mode === "daily") { mode = "monthly"; S.histMode = "monthly"; list = S.sessions.slice(); }
  document.querySelectorAll("#histMode button").forEach((b) => b.classList.toggle("active", b.dataset.mode === mode));
  const groups = groupSessions(list, mode);
  const gapTxt = S.gapDays === null ? "" : (S.gapDays < 1 ? " Last visit today." : " Last visit " + Math.round(S.gapDays) + " day(s) ago.");
  $("histNote").textContent = (mode === "daily" ? "Daily view \u2014 last 30 days." : "Monthly view \u2014 last 12 months.") + gapTxt;
  const labels = groups.map((g) => g.label);
  const lastG = groups[groups.length - 1], prevG = groups.length > 1 ? groups[groups.length - 2] : null;
  const card = (label, key, unit, d) => {
    const c = lastG[key], p = prevG ? prevG[key] : null;
    let delta = '<div class="d same">first record</div>';
    if (c && p) { const df = c.avg - p.avg; delta = Math.abs(df) < 0.05 ? '<div class="d same">no change</div>' : '<div class="d ' + (df > 0 ? "up" : "down") + '">' + (df > 0 ? "\u25B2 +" : "\u25BC ") + df.toFixed(d) + " vs previous</div>"; }
    return '<div class="hist-card glass"><div class="l">' + label + '</div><div class="v">' + (c ? c.avg.toFixed(d) + " <small style='font-size:.7rem;color:#94a3b8'>" + unit + "</small>" : "--") + "</div>" + delta + "</div>";
  };
  $("histCards").innerHTML =
    '<div class="hist-card glass"><div class="l">Sessions</div><div class="v">' + list.length + '</div><div class="d same">in this view</div></div>' +
    '<div class="hist-card glass"><div class="l">Last visit</div><div class="v" style="font-size:1rem">' + fmtDate(S.sessions[S.sessions.length - 1].ts) + "</div></div>" +
    card("Avg heart rate", "hr", "BPM", 0) + card("Avg SpO\u2082", "spo2", "%", 1) + card("Avg body temp", "bodyTemp", "\u00B0C", 1);
  let t = '<table class="log-table"><thead><tr><th>' + (mode === "daily" ? "Date" : "Month") + "</th><th>Visits</th><th>Status</th><th>Heart rate (min\u2013max, avg)</th><th>SpO\u2082 (min\u2013max, avg)</th><th>Body temp (min\u2013max, avg)</th></tr></thead><tbody>";
  const cell = (m, d) => (m ? m.min.toFixed(d) + "\u2013" + m.max.toFixed(d) + ", <b>" + m.avg.toFixed(d) + "</b>" : "--");
  groups.slice().reverse().forEach((g) => { t += "<tr><td>" + g.label + "</td><td>" + g.visits + "</td><td>" + ST_TXT[Math.min(2, g.worst)] + "</td><td>" + cell(g.hr, 0) + "</td><td>" + cell(g.spo2, 1) + "</td><td>" + cell(g.bodyTemp, 1) + "</td></tr>"; });
  $("histTable").innerHTML = t + "</tbody></table>";
  loadChartJs().then(() => {
    $("chartMsg").textContent = "";
    lineChart("chHr", labels, groups, "hr", "#e11d48", 50, 110);
    lineChart("chSpo2", labels, groups, "spo2", "#2563eb", 88, 100);
    lineChart("chTemp", labels, groups, "bodyTemp", "#ea580c", 35, 38.5);
    statusChart(labels, groups);
  }).catch(() => { $("chartMsg").textContent = "Charts need internet (to load the chart library). The table above works offline."; });
}
document.querySelectorAll("#histMode button").forEach((b) => b.addEventListener("click", () => { S.histMode = b.dataset.mode; renderHistory(); }));
/* ------------------------------------------------------------ data logging */
const LOG_KEY = "vk_log_v1", MAX_LOG_ROWS = 500;
let logData = [], logTimer = null, logRunning = false;
function fmtLogTime(d) { return d.toLocaleString([], { year: "numeric", month: "2-digit", day: "2-digit", hour: "2-digit", minute: "2-digit", second: "2-digit" }); }
function captureLogRow() {
  const b = parseInt($("bpm").textContent, 10), v = lastVitals;
  return { ts: fmtLogTime(new Date()), bpm: (!isNaN(b) && $("bpm").textContent !== "--") ? b : "", spo2: (v.spo2Valid && v.spo2 > 0) ? v.spo2 : "", bodyT: v.bodyT > -100 ? v.bodyT.toFixed(1) : "", roomT: v.bme ? v.roomT.toFixed(1) : "", hum: v.bme ? v.hum.toFixed(1) : "" };
}
function updateLogTable() {
  const tb = $("logTableBody");
  if (!logData.length) { tb.innerHTML = '<tr><td colspan="7" class="log-empty">No data logged yet. Press Start to begin recording.</td></tr>'; $("logCount").textContent = "0 records"; return; }
  $("logCount").textContent = logData.length + " record" + (logData.length === 1 ? "" : "s");
  let h = "";
  for (let i = Math.max(0, logData.length - 200); i < logData.length; i++) {
    const r = logData[i], f = (x) => (x !== "" ? x : "--");
    h += "<tr><td>" + (i + 1) + "</td><td>" + r.ts + "</td><td>" + f(r.bpm) + "</td><td>" + f(r.spo2) + "</td><td>" + f(r.bodyT) + "</td><td>" + f(r.roomT) + "</td><td>" + f(r.hum) + "</td></tr>";
  }
  tb.innerHTML = h;
  const sc = tb.closest(".logging-table-scroll"); if (sc) sc.scrollTop = sc.scrollHeight;
}
function saveLogData() { try { localStorage.setItem(LOG_KEY, JSON.stringify(logData)); } catch (e) {} }
function addLogEntry() { logData.push(captureLogRow()); if (logData.length > MAX_LOG_ROWS) logData.shift(); updateLogTable(); saveLogData(); }
const logMs = () => parseInt($("logInterval").value, 10) || 5000;
function startLogging() { if (logRunning) return; logRunning = true; $("logStatus").textContent = "Recording"; $("logStatus").className = "log-status-pill running"; addLogEntry(); logTimer = setInterval(addLogEntry, logMs()); }
function stopLogging() { logRunning = false; if (logTimer) { clearInterval(logTimer); logTimer = null; } $("logStatus").textContent = "Stopped"; $("logStatus").className = "log-status-pill stopped"; }
function exportLogExcel() {
  if (!logData.length) { alert("No data to export. Start logging first."); return; }
  const p = S.profile || {};
  const cell = (v) => '"' + String(v == null ? "" : v).replace(/"/g, '""') + '"';
  const rows = [["VitalKit - Vitals Data Log"], [], ["Name", p.name || "Guest"], ["Email", S.user ? S.user.email : "N/A"], ["Age", calcAge(p.dob) !== null ? calcAge(p.dob) + " years" : "N/A"], ["Gender", p.gender || "N/A"], ["Blood Group", p.bloodGroup || "N/A"], ["Export Date", fmtLogTime(new Date())], ["Logging Interval", (logMs() / 1000) + " seconds"], ["Total Records", logData.length], [], ["#", "Timestamp", "BPM", "SpO2 (%)", "Body Temp (C)", "Room Temp (C)", "Humidity (%)"]];
  logData.forEach((r, i) => rows.push([i + 1, r.ts, r.bpm, r.spo2, r.bodyT, r.roomT, r.hum]));
  const csv = rows.map((r) => r.map(cell).join(",")).join("\r\n");
  const url = URL.createObjectURL(new Blob(["\ufeff" + csv], { type: "application/vnd.ms-excel;charset=utf-8;" }));
  const a = document.createElement("a");
  a.href = url; a.download = "VitalKit_" + (p.name || "Guest").replace(/[^a-z0-9]/gi, "_") + "_" + new Date().toISOString().slice(0, 10) + ".xls";
  document.body.appendChild(a); a.click(); document.body.removeChild(a); URL.revokeObjectURL(url);
}
(function initLogging() {
  try { const s = localStorage.getItem(LOG_KEY); if (s) logData = JSON.parse(s); } catch (e) { logData = []; }
  updateLogTable();
  $("logInterval").addEventListener("change", () => { $("logIntervalLabel").textContent = "Every " + (logMs() / 1000) + "s"; if (logRunning) { stopLogging(); startLogging(); } });
  $("btnLogStart").addEventListener("click", startLogging);
  $("btnLogStop").addEventListener("click", stopLogging);
  $("btnLogClear").addEventListener("click", () => { if (!logData.length || confirm("Clear all logged data?")) { stopLogging(); logData = []; try { localStorage.removeItem(LOG_KEY); } catch (e) {} updateLogTable(); } });
  $("btnLogExport").addEventListener("click", exportLogExcel);
})();
renderAccount();
renderHistory();
pollEcg();
pollVitals();
</script>
<script type="module">
/* Firebase (browser side). Loaded lazily so the live dashboard still works with no internet. */
(async () => {
  const fail = (msg) => { window.FB_STATE = { ok: false, msg: msg }; window.dispatchEvent(new Event("fb-state")); };
  try {
    const cfg = await (await fetch("/api/fbconfig", { cache: "no-store" })).json();
    if (!cfg.apiKey || String(cfg.apiKey).indexOf("YOUR_") === 0) { fail("Cloud login is not set up yet (add your Firebase keys in firebase_config.h). Guest mode works."); return; }
    if (!navigator.onLine) {
      fail("Offline hotspot mode: guest dashboard is available; cloud login/history require internet.");
      return;
    }
    const B = "https://www.gstatic.com/firebasejs/10.12.2/";
    const [appM, A, D] = await Promise.all([import(B + "firebase-app.js"), import(B + "firebase-auth.js"), import(B + "firebase-database.js")]);
    const app = appM.initializeApp(cfg);
    const auth = A.getAuth(app);
    await A.setPersistence(auth, A.browserSessionPersistence);   /* login ends when the tab closes (safe on shared devices) */
    const db = D.getDatabase(app);
    let signingUp = false;
    window.FB = {
      async logIn(e, p) { await A.signInWithEmailAndPassword(auth, e, p); },
      async signUp(e, p, profile) {
        signingUp = true;
        try {
          const c = await A.createUserWithEmailAndPassword(auth, e, p);
          await D.set(D.ref(db, "users/" + c.user.uid + "/profile"), Object.assign({}, profile, { email: e, createdAt: D.serverTimestamp() }));
        } finally { signingUp = false; }
        if (window.onFbAuth) window.onFbAuth(auth.currentUser);
      },
      async logOut() { await A.signOut(auth); },
      async reset(e) { await A.sendPasswordResetEmail(auth, e); },
      async getProfile(uid) { const s = await D.get(D.ref(db, "users/" + uid + "/profile")); return s.exists() ? s.val() : null; },
      async saveProfile(uid, d) { await D.update(D.ref(db, "users/" + uid + "/profile"), d); },
      async saveSession(uid, d) { await D.push(D.ref(db, "users/" + uid + "/sessions"), Object.assign({}, d, { ts: D.serverTimestamp() })); },
      async loadSessions(uid) {
        const q = D.query(D.ref(db, "users/" + uid + "/sessions"), D.orderByChild("ts"), D.limitToLast(400));
        const snap = await D.get(q);
        const out = [];
        snap.forEach((c) => { out.push(Object.assign({ id: c.key }, c.val())); });
        out.sort((a, b) => a.ts - b.ts);
        return out;
      }
    };
    A.onAuthStateChanged(auth, (u) => { if (signingUp) return; if (window.onFbAuth) window.onFbAuth(u); });
    window.FB_STATE = { ok: true };
    window.dispatchEvent(new Event("fb-state"));
  } catch (e) {
    fail("Cloud login unavailable (this device may have no internet). Live vitals still work.");
  }
})();
</script>
</body> </html>
)rawliteral";
#endif
