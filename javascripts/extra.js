/* ═══════════════════════════════════════════════════════════════════════════
   METRICS-DRIVEN VERIFICATION — Custom JavaScript
   ═══════════════════════════════════════════════════════════════════════════ */

document.addEventListener('DOMContentLoaded', () => {

  // ── Scroll progress bar ─────────────────────────────────────────────────
  const bar = document.createElement('div');
  bar.className = 'scroll-progress';
  document.body.prepend(bar);
  window.addEventListener('scroll', () => {
    const pct = (window.scrollY / (document.body.scrollHeight - window.innerHeight)) * 100;
    bar.style.width = Math.min(pct, 100) + '%';
  }, { passive: true });

  // ── Animate stat numbers ────────────────────────────────────────────────
  const counters = document.querySelectorAll('.stat-number[data-target]');
  const animateCounter = (el) => {
    const target = parseInt(el.dataset.target, 10);
    const duration = 1200;
    const step = target / (duration / 16);
    let current = 0;
    const timer = setInterval(() => {
      current = Math.min(current + step, target);
      el.textContent = Math.floor(current).toLocaleString();
      if (current >= target) clearInterval(timer);
    }, 16);
  };

  if ('IntersectionObserver' in window) {
    const observer = new IntersectionObserver((entries) => {
      entries.forEach(e => {
        if (e.isIntersecting) {
          animateCounter(e.target);
          observer.unobserve(e.target);
        }
      });
    }, { threshold: 0.4 });
    counters.forEach(c => observer.observe(c));
  } else {
    counters.forEach(c => (c.textContent = c.dataset.target));
  }

  // ── Keyboard shortcut: press F to flip all flashcards ──────────────────
  document.addEventListener('keydown', (e) => {
    if (e.key === 'f' && !e.ctrlKey && !e.metaKey &&
        document.activeElement.tagName !== 'INPUT' &&
        document.activeElement.tagName !== 'TEXTAREA') {
      document.querySelectorAll('details.flashcard').forEach(d => {
        d.open = !d.open;
      });
    }
  });

  // ── Copy TC-ID on click ─────────────────────────────────────────────────
  document.querySelectorAll('.tc-table td:first-child').forEach(td => {
    td.title = 'Click to copy TC-ID';
    td.style.cursor = 'pointer';
    td.addEventListener('click', () => {
      navigator.clipboard?.writeText(td.textContent.trim()).then(() => {
        const orig = td.textContent;
        td.textContent = '✓ Copied!';
        setTimeout(() => (td.textContent = orig), 1200);
      });
    });
  });

  // ── Coverage bars: animate on scroll ───────────────────────────────────
  const fills = document.querySelectorAll('.coverage-fill[data-pct]');
  if ('IntersectionObserver' in window) {
    const barObs = new IntersectionObserver((entries) => {
      entries.forEach(e => {
        if (e.isIntersecting) {
          e.target.style.width = e.target.dataset.pct + '%';
          barObs.unobserve(e.target);
        }
      });
    }, { threshold: 0.3 });
    fills.forEach(f => { f.style.width = '0%'; barObs.observe(f); });
  }

  // ── Add "Back to top" smooth anchor behaviour ───────────────────────────
  document.querySelectorAll('a[href^="#"]').forEach(a => {
    a.addEventListener('click', e => {
      const target = document.querySelector(a.getAttribute('href'));
      if (target) {
        e.preventDefault();
        target.scrollIntoView({ behavior: 'smooth', block: 'start' });
      }
    });
  });

  // ── Domain card hover colour pulse ──────────────────────────────────────
  document.querySelectorAll('.domain-card').forEach(card => {
    card.addEventListener('mouseenter', () => {
      card.style.borderColor = getComputedStyle(card)
        .getPropertyValue('--card-accent').trim() || '#7c4dff';
    });
    card.addEventListener('mouseleave', () => {
      card.style.borderColor = '';
    });
  });

});
