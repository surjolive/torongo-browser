const form = document.querySelector('#domainForm');
const input = document.querySelector('#domain');
const list = document.querySelector('#domains');

function loadDomains() {
  try {
    const value = JSON.parse(localStorage.getItem('torongo-webmaster-domains') || '[]');
    return Array.isArray(value) ? value : [];
  } catch {
    return [];
  }
}

function render() {
  const domains = loadDomains();
  list.replaceChildren();
  if (!domains.length) {
    list.innerHTML = '<li class="empty">No domains registered.</li>'; return;
  }
  domains.forEach(domain => {
    const item = document.createElement('li');
    const name = document.createElement('span');
    const remove = document.createElement('button');
    name.textContent = domain;
    remove.type = 'button';
    remove.textContent = 'Remove';
    remove.className = 'remove';
    remove.addEventListener('click', () => {
      localStorage.setItem('torongo-webmaster-domains', JSON.stringify(loadDomains().filter(value => value !== domain)));
      render();
    });
    item.append(name, remove);
    list.append(item);
  });
}

form.addEventListener('submit', event => {
  event.preventDefault();
  const domain = input.value.trim().toLowerCase().replace(/^https?:\/\//, '').replace(/\/$/, '');
  if (!/^([a-z0-9-]+\.)+[a-z]{2,}$/.test(domain)) {
    input.setCustomValidity('Enter a valid domain such as example.com');
    input.reportValidity();
    return;
  }
  input.setCustomValidity('');
  const domains = loadDomains();
  if (!domains.includes(domain)) {
    domains.push(domain);
    localStorage.setItem('torongo-webmaster-domains', JSON.stringify(domains));
  }
  input.value = '';
  render();
});

render();
