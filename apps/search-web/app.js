const API_BASE = 'http://127.0.0.1:8080';
const form = document.querySelector('#searchForm');
const input = document.querySelector('#query');
const results = document.querySelector('#results');
const status = document.querySelector('#status');
let category = 'web';

document.querySelectorAll('[data-category]').forEach(button => {
  button.addEventListener('click', () => {
    document.querySelector('.categories .active')?.classList.remove('active');
    button.classList.add('active');
    category = button.dataset.category;
    if (input.value.trim()) form.requestSubmit();
  });
});

const initialQuery = new URLSearchParams(location.search).get('q');
if (initialQuery) {
  input.value = initialQuery;
  form.requestSubmit();
}

form.addEventListener('submit', async event => {
  event.preventDefault();
  const query = input.value.trim();
  if (!query) return;
  status.textContent = 'Searching the TORONGO index…';
  results.replaceChildren();

  try {
    const endpoint = category === 'web'
      ? `${API_BASE}/api/v1/search?q=${encodeURIComponent(query)}&limit=20`
      : `${API_BASE}/api/v1/search/${encodeURIComponent(category)}?q=${encodeURIComponent(query)}&limit=20`;
    const response = await fetch(endpoint);
    if (!response.ok) throw new Error(`Search API returned ${response.status}`);
    const data = await response.json();
    status.textContent = `${data.total} result${data.total === 1 ? '' : 's'} from the TORONGO independent index`;

    if (!data.results.length) {
      results.innerHTML = '<div class="empty">No indexed pages match this query yet.</div>';
      return;
    }
    results.innerHTML = data.results.map(item => `
      <article>
        <a href="${escapeAttribute(item.url)}" target="_blank" rel="noopener noreferrer">${escapeHtml(item.title)}</a>
        <span>${escapeHtml(item.domain)}</span>
        <p>${escapeHtml(item.description)}</p>
      </article>`).join('');
  } catch (error) {
    status.textContent = 'Search API unavailable';
    results.innerHTML = `<div class="empty">${escapeHtml(error.message)}. Start the TORONGO API on port 8080.</div>`;
  }
});

function escapeHtml(value) {
  const element = document.createElement('div');
  element.textContent = value ?? '';
  return element.innerHTML;
}

function escapeAttribute(value) {
  return String(value ?? '').replaceAll('&', '&amp;').replaceAll('"', '&quot;').replaceAll('<', '&lt;').replaceAll('>', '&gt;');
}
